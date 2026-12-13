#ifndef RPG_RELATAVEL_HPP
#define RPG_RELATAVEL_HPP

#include <string>

class Relatavel {
public:
    virtual ~Relatavel() = default;
    [[nodiscard]] virtual std::string relatarEstado() const = 0;
};

#endif