#ifndef RPG_ATAQUECRITICO_HPP
#define RPG_ATAQUECRITICO_HPP

class AtaqueCritico {
public:
    virtual int DanoCritico(int dano, int critico) const = 0;
    virtual ~AtaqueCritico() = default;
};

#endif