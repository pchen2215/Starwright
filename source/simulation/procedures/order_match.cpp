#include "all_procedures.h"
#include "common/random/random.h"

/// <summary>
/// Matches a single order to order(s) of the opposite type at an equal or better price level.
/// The function will modify the quantity demanded/offered for matched orders and will erase
/// orders if they were completely filled. The function will produce a list of requests of
/// items that should be moved between inventories as a result of the matched orders. If the
/// quantity demanded/offered by the order can not be reduced to zero, the order will be
/// emplaced into the order book; otherwise the order will be erased.
/// </summary>
/// <typeparam name="SameMap">order_book::ask_map or order_book::buy_map.</typeparam>
/// <typeparam name="OtherMap">order_book::buy_map or order_book::ask_map.</typeparam>
/// <param name="curr_id">The asset ID of the currency of the payment.</param>
/// <param name="asset_id">The asset ID of the asset being bought/sold.</param>
/// <param name="order_id">The ID of the order to match.</param>
/// <param name="same_map">The order book map containing orders of the
/// same type as the order.</param>
/// <param name="other_map">The order book map containing orders of the
/// opposing type as the order.</param>
/// <param name="orders">The map of orders in the order context.</param>
/// <param name="reqs">The request queue to enqueue to.</param>
template <typename SameMap, typename OtherMap>
void match(id_t curr_id, id_t asset_id, id_t order_id, SameMap& same_map, OtherMap& other_map,
           ds::index_map<id_t, order_cmp>& orders, rq::queue<rq::move_item>& reqs) {
    order_cmp& order = orders[order_id];

    // Check best price level on opposite map until there is no same or better price
    auto it = other_map.begin();
    while (it != other_map.end() && order.quantity != 0) {
        order_book::level_t& level = it->second;

        // End matchmaking if the price is incompatible
        if constexpr (std::is_same<SameMap, order_book::ask_map>::value) {
            if (it->first < order.price) { break; }
        } else if (it->first > order.price) { break; }

        // Match to opposite orders on price level until level or order is exhausted
        while (!level.empty() && order.quantity != 0) {
            order_cmp& match = orders[level.front()];

            // Reduce quantity demanded/offered on both orders
            uint64 amount = std::min(order.quantity, match.quantity);
            order.quantity -= amount;
            match.quantity -= amount;
            price_t payment = match.price * amount;

            // Create request to transfer items and payment
            if constexpr (std::is_same<SameMap, order_book::ask_map>::value) {
                reqs.enqueue(order.inventory, match.inventory, asset_id, amount);
                reqs.enqueue(match.inventory, order.inventory, curr_id, payment);
            } else {
                reqs.enqueue(match.inventory, order.inventory, asset_id, amount);
                reqs.enqueue(order.inventory, match.inventory, curr_id, payment);
            }

            // Remove the match if its quantity demanded/offered was reduced to zero
            if (match.quantity == 0) {
                orders.erase(level.front());
                level.pop();
                if (level.empty()) {
                    other_map.erase(it++);
                    break;
                }
            }
        }
    }

    // Remove order if the quantity demanded/offered was reduced to zero
    if (order.quantity == 0) {
        orders.erase(order_id);
    // Add order to book if there is still quantity demanded/offered
    } else same_map[order.price].emplace(order_id);
}

rq::queue<rq::move_item> ctxproc::order_match_procedure(OrderContext& context) {
    ds::index_map<id_t, order_cmp>& orders = context._orders;
    rq::queue<rq::move_item> reqs;

    // Matchmake on all queued orders in order books
    for (order_book& book: context._order_books) {
        // Create aliases
        order_book::ask_map& asks = book.asks;
        order_book::bid_map& bids = book.bids;
        id_t& curr_id = book.currency;
        id_t& asset_id = book.asset;

        // Process queue in random order for fairness
        std::shuffle(book.queue.begin(), book.queue.end(), rng::get_engine());
        while (!book.queue.empty()) {
            auto& [order_id, type] = book.queue.back();

            // Match buy order to existing sell orders
            if (type == order_type::BUY) {
                match(curr_id, asset_id, order_id, bids, asks, orders, reqs);
            // Match sell order to existing buy orders
            } else match(curr_id, asset_id, order_id, asks, bids, orders, reqs);

            // Remove from queue
            book.queue.pop_back();
        }
    }

    // Return
    return reqs;
}
