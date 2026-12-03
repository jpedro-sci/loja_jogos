#ifndef LOJA_JOGOS_CONTADOR_DE_INSTANCIAS_HPP
#define LOJA_JOGOS_CONTADOR_DE_INSTANCIAS_HPP

namespace loja_jogos {

template <typename T>
class ContadorDeInstancias {
public:
    static int vivos() { return vivos_; }
    static int criados() { return criados_; }

protected:
    ContadorDeInstancias() {
        ++vivos_;
        ++criados_;
    }

    ContadorDeInstancias(const ContadorDeInstancias&) {
        ++vivos_;
        ++criados_;
    }

    ~ContadorDeInstancias() {
        --vivos_;
    }

private:
    inline static int vivos_ = 0;
    inline static int criados_ = 0;
};

}

#endif