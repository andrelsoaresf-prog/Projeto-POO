#ifndef RPG_HEROICO_HPP
#define RPG_HEROICO_HPP

class Heroico{
public:
    virtual bool heroico() const = 0;
    virtual ~Heroico() = default;
};

#endif