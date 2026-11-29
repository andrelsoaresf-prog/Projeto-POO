#ifndef _ATAQUECRITICO_HPP_
#define _ATAQUECRITICO_HPP_

class AtaqueCritico {
public:
    virtual int DanoCritico(int dano, int critico) const = 0;
    virtual ~AtaqueCritico() = default;
};

#endif