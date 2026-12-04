#ifndef RPG_CONTADOR_DE_INSTANCIAS_HPP
#define RPG_CONTADOR_DE_INSTANCIAS_HPP

template <typename T>
class ContadorDeInstancias {
    inline static int vivos_ = 0;
    inline static int criados_ = 0;

protected:
    ContadorDeInstancias() noexcept {
        ++vivos_;
        ++criados_;
    }

    ContadorDeInstancias(const ContadorDeInstancias&) noexcept {
        ++vivos_;
        ++criados_;
    }

    ContadorDeInstancias(ContadorDeInstancias&&) noexcept {
        ++vivos_;
        ++criados_;
    }

    ~ContadorDeInstancias() noexcept {
        --vivos_;
    }

    ContadorDeInstancias& operator=(const ContadorDeInstancias&) = default;
    ContadorDeInstancias& operator=(ContadorDeInstancias&&) = default;

public:
    [[nodiscard]] static int vivos() noexcept { return vivos_; }
    [[nodiscard]] static int criados() noexcept { return criados_; }
};

#endif