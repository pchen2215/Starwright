#ifndef __ID_H
#define __ID_H

using ID = uint32_t;
constexpr ID null_id = (ID)-1;

class IDAssigner {
public:
    IDAssigner() = default;
    IDAssigner(const IDAssigner& other) = delete;
    ~IDAssigner() = default;

    /// <summary>
    /// Assigns a unique ID number. The ID number is guaranteed to be either a
    /// completely new ID from this assigner or an ID that was previously assigned
    /// and then unassigned. The returned ID is guaranteed to not be returned by
    /// this assigner's assign() again until after it has been unassigned.
    /// </summary>
    /// <returns>The ID number.</returns>
    inline ID assign() {
        if (!_recycle.empty()) {
            ID id = _recycle.back();
            _recycle.pop_back();
            return id;
        } else return _next++;
    }

    /// <summary>
    /// Unassigns an ID number and makes it avaliable for future reuse.
    /// </summary>
    /// <param name="id">The ID number to unassign.</param>
    inline void unassign(ID id) { _recycle.push_back(id); }

private:
    ID _next;
    std::vector<ID> _recycle;
};

#endif
