#ifndef MARKET_H
#define MARKET_H

class Agent;
class Inventory;
class Location;

class Market {
public:	// ========================================================================================
    Market(Location& location);

    // temp function
    void print_market_state(asset_id_t asset_id) const;
    class Order {
        friend class Market;
    public:
        Order(const Market& market,
              Agent& issuer,
              asset_id_t asset_id,
              c_amount price,
              c_amount quantity,
              Inventory& inventory);
        virtual ~Order() = 0;

        asset_id_t asset_id() const;
        c_amount quantity() const;
        c_amount price() const;
        Inventory& inventory();
        const Inventory& inventory() const;

        virtual bool is_bid() const;
        virtual bool is_ask() const;
        bool is_complete() const;
    protected:
        const Market& m_market;
        Agent& m_issuer;
        asset_id_t m_asset_id;
        const c_amount m_price;
        c_amount m_quantity = 0;
        Inventory* m_inventory = nullptr; // origin/destination of item being exchanged
        size_t m_pos = 0; // index of the order in its price level
    };

    class BuyOrder: public Order {
    public:
        BuyOrder(const Market& market,
                 Agent& issuer,
                 asset_id_t asset_id,
                 c_amount price,
                 c_amount quantity,
                 Inventory& inventory);
        ~BuyOrder();

        bool is_bid() const;
        void set_destination(Inventory* new_destination);
    };
    class SellOrder: public Order {
    public:
        SellOrder(const Market& market,
                  Agent& issuer,
                  asset_id_t asset_id,
                  c_amount price,
                  c_amount quantity,
                  Inventory& inventory);
        ~SellOrder();

        bool is_ask() const;
    };
    Order* bid(Agent& issuer,
               asset_id_t asset_id,
               c_amount price,
               c_amount quantity,
               Inventory& deliver_to);
    Order* ask(Agent& issuer,
               asset_id_t asset_id,
               c_amount price,
               c_amount quantity,
               Inventory& item_location);
    void remove_order(Order& order);
private: // =======================================================================================
    Location& m_location;
    std::unordered_map<asset_id_t, std::map<c_amount, std::vector<Order*>>> m_bids;
    std::unordered_map<asset_id_t, std::map<c_amount, std::vector<Order*>>> m_asks;

    Order* create_order(Order* new_order);
    void fulfill_order(Order* bid, Order* ask, c_amount amount);
    // Generates a distribution scheme across a price level
    // Returns true if all orders will be cleared
    bool distribute(c_amount desired,
                    const std::vector<Order*>& orders,
                    std::vector<c_amount>& distribution) const;
}; // =============================================================================================

#endif
