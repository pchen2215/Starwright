#ifndef NAME_H
#define NAME_H

class Name {
public:
    /**
     * @brief Constructor.
     * @param primary The primary name.
     */
    Name(const std::string& primary);

    // @brief Getter for primary name.
    const std::string& primary() const;

    /**
     * @brief Setter for primary name.
     * @param primary The new primary name.
     * @param preserve Whether or not to preserve the current name as an alias.
     */
    void set_primary(const std::string& primary, bool preserve);

    // @brief Getter for aliases.
    const std::set<std::string>& aliases() const;

    /**
     * @brief Adds an alias of this name.
     * @param alias The alias to add.
     */
    void add_alias(const std::string& alias);

    /**
     * @brief Removes an alias of this name.
     * @param alias The alias to remove.
     */
    void remove_alias(const std::string& alias);
private:
    std::string m_primary;
    std::set<std::string> m_aliases;
};

#endif
