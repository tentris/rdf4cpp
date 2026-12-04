#ifndef RDF4CPP_PRECISIONVARIANT_HPP
#define RDF4CPP_PRECISIONVARIANT_HPP

#include <rdf4cpp/Int128.hpp>
#include <rdf4cpp/Int128Ext.hpp>
#include <rdf4cpp/util/boost_int.hpp>
#include <rdf4cpp/datatypes/LiteralDatatype.hpp>

#include <expected>
#include <limits>

#include <dice/template-library/variant2.hpp>
#include <boost/container_hash/hash.hpp>

namespace rdf4cpp::util {
    template<typename Small, typename Big>
    struct PrecisionVariant;
}

namespace dice::template_library {
    // overloads for get<index>
    template<size_t ix, typename T, typename U>
    [[nodiscard]] constexpr std::variant_alternative_t<ix, variant2<T, U>> const &get(rdf4cpp::util::PrecisionVariant<T, U> const &var) {
        return get<ix>(var.value_);
    }

    template<size_t ix, typename T, typename U>
    [[nodiscard]] constexpr std::variant_alternative_t<ix, variant2<T, U>> &get(rdf4cpp::util::PrecisionVariant<T, U> &var) {
        return get<ix>(var.value_);
    }

    template<size_t ix, typename T, typename U>
    [[nodiscard]] constexpr std::variant_alternative_t<ix, variant2<T, U>> const &&get(rdf4cpp::util::PrecisionVariant<T, U> const &&var) {
        return get<ix>(std::move(var.value_));
    }

    template<size_t ix, typename T, typename U>
    [[nodiscard]] constexpr std::variant_alternative_t<ix, variant2<T, U>> &&get(rdf4cpp::util::PrecisionVariant<T, U> &&var) { // NOLINT(*-rvalue-reference-param-not-moved)
        return get<ix>(std::move(var.value_));
    }

    template<size_t ix, typename T, typename U>
    [[nodiscard]] constexpr std::variant_alternative_t<ix, variant2<T, U>> const *get_if(rdf4cpp::util::PrecisionVariant<T, U> const *var) noexcept {
        if (var == nullptr) {
            return nullptr;
        }

        return get_if<ix>(&var->value_);
    }

    template<size_t ix, typename T, typename U>
    [[nodiscard]] constexpr std::variant_alternative_t<ix, variant2<T, U>> *get_if(rdf4cpp::util::PrecisionVariant<T, U> *var) noexcept {
        if (var == nullptr) {
            return nullptr;
        }

        return get_if<ix>(&var->value_);
    }

    // overloads of get<type>
    template<typename X, typename T, typename U>
    [[nodiscard]] constexpr X const &get(rdf4cpp::util::PrecisionVariant<T, U> const &var) {
        return get<X>(var.value_);
    }

    template<typename X, typename T, typename U>
    [[nodiscard]] constexpr X &get(rdf4cpp::util::PrecisionVariant<T, U> &var) {
        return get<X>(var.value_);
    }

    template<typename X, typename T, typename U>
    [[nodiscard]] constexpr X const &&get(rdf4cpp::util::PrecisionVariant<T, U> const &&var) {
        return get<X>(std::move(var.value_));
    }

    template<typename X, typename T, typename U>
    [[nodiscard]] constexpr X &&get(rdf4cpp::util::PrecisionVariant<T, U> &&var) { // NOLINT(*-rvalue-reference-param-not-moved)
        return get<X>(std::move(var.value_));
    }

    template<typename X, typename T, typename U>
    [[nodiscard]] constexpr X const *get_if(rdf4cpp::util::PrecisionVariant<T, U> const *var) noexcept {
        if (var == nullptr) {
            return nullptr;
        }

        return get_if<X>(&var->value_);
    }

    template<typename X, typename T, typename U>
    [[nodiscard]] constexpr X *get_if(rdf4cpp::util::PrecisionVariant<T, U> *var) noexcept {
        if (var == nullptr) {
            return nullptr;
        }

        return get_if<X>(&var->value_);
    }

    // overload for holds_alternative
    template<typename X, typename T, typename U>
    [[nodiscard]] constexpr bool holds_alternative(rdf4cpp::util::PrecisionVariant<T, U> const &var) noexcept {
        return holds_alternative<X>(var.value_);
    }

    // overloads for visit
    template<typename F, typename T, typename U>
    constexpr decltype(auto) visit(F &&visitor, rdf4cpp::util::PrecisionVariant<T, U> const &var) {
        return visit(std::forward<F>(visitor), var.value_);
    }

    template<typename F, typename T, typename U>
    constexpr decltype(auto) visit(F &&visitor, rdf4cpp::util::PrecisionVariant<T, U> &var) {
        return visit(std::forward<F>(visitor), var.value_);
    }

    template<typename F, typename T, typename U>
    constexpr decltype(auto) visit(F &&visitor, rdf4cpp::util::PrecisionVariant<T, U> const &&var) {
        return visit(std::forward<F>(visitor), std::move(var.value_));
    }

    template<typename F, typename T, typename U>
    constexpr decltype(auto) visit(F &&visitor, rdf4cpp::util::PrecisionVariant<T, U> &&var) { // NOLINT(*-rvalue-reference-param-not-moved)
        return visit(std::forward<F>(visitor), std::move(var.value_));
    }
}

namespace rdf4cpp::util {
    template<typename Small, typename Big>
    struct PrecisionVariant {
        using small_type = Small;
        using big_type = Big;

    private:
        dice::template_library::variant2<Small, Big> value_;

        // overloads for get<index>
        template<size_t ix, typename T, typename U>
        friend constexpr std::variant_alternative_t<ix, dice::template_library::variant2<T, U>> const &dice::template_library::get(PrecisionVariant<T, U> const &var);
        template<size_t ix, typename T, typename U>
        friend constexpr std::variant_alternative_t<ix, dice::template_library::variant2<T, U>> &dice::template_library::get(PrecisionVariant<T, U> &var);
        template<size_t ix, typename T, typename U>
        friend constexpr std::variant_alternative_t<ix, dice::template_library::variant2<T, U>> const &&dice::template_library::get(PrecisionVariant<T, U> const &&var);
        template<size_t ix, typename T, typename U>
        friend constexpr std::variant_alternative_t<ix, dice::template_library::variant2<T, U>> &&dice::template_library::get(PrecisionVariant<T, U> &&var);
        template<size_t ix, typename T, typename U>
        friend constexpr std::variant_alternative_t<ix, dice::template_library::variant2<T, U>> const *dice::template_library::get_if(PrecisionVariant<T, U> const *var) noexcept;
        template<size_t ix, typename T, typename U>
        friend constexpr std::variant_alternative_t<ix, dice::template_library::variant2<T, U>> *dice::template_library::get_if(PrecisionVariant<T, U> *var) noexcept;

        // overloads of get<type>
        template<typename X, typename T, typename U>
        friend constexpr X const &dice::template_library::get(PrecisionVariant<T, U> const &var);
        template<typename X, typename T, typename U>
        friend constexpr X &dice::template_library::get(PrecisionVariant<T, U> &var);
        template<typename X, typename T, typename U>
        friend constexpr X const &&dice::template_library::get(PrecisionVariant<T, U> const &&var);
        template<typename X, typename T, typename U>
        friend constexpr X &&dice::template_library::get(PrecisionVariant<T, U> &&var);
        template<typename X, typename T, typename U>
        friend constexpr X const *dice::template_library::get_if(PrecisionVariant<T, U> const *var) noexcept;
        template<typename X, typename T, typename U>
        friend constexpr X *dice::template_library::get_if(PrecisionVariant<T, U> *var) noexcept;

        // overload for holds_alternative
        template<typename X, typename T, typename U>
        friend constexpr bool dice::template_library::holds_alternative(PrecisionVariant<T, U> const &var) noexcept;

        // overloads for visit
        template<typename F, typename T, typename U>
        friend constexpr decltype(auto) dice::template_library::visit(F &&visitor, PrecisionVariant<T, U> const &var);
        template<typename F, typename T, typename U>
        friend constexpr decltype(auto) dice::template_library::visit(F &&visitor, PrecisionVariant<T, U> &var);
        template<typename F, typename T, typename U>
        friend constexpr decltype(auto) dice::template_library::visit(F &&visitor, PrecisionVariant<T, U> const &&var);
        template<typename F, typename T, typename U>
        friend constexpr decltype(auto) dice::template_library::visit(F &&visitor, PrecisionVariant<T, U> &&var);

        static Big const &convert(PrecisionVariant const& in, Big& storage) {
            return dice::template_library::visit([&]<typename C>(C const& c) -> Big const& {
                if constexpr (std::is_same_v<C, Big>) {
                    return c;
                }
                else {
                    storage = Big{c};
                    return storage;
                }
            }, in);
        };

    public:
        explicit PrecisionVariant(small_type s) : value_(std::move(s)) {}
        explicit PrecisionVariant(big_type b) : value_(std::move(b)) {}
        PrecisionVariant() : PrecisionVariant(small_type{0}) {}

        static PrecisionVariant parse(std::string_view s, auto f) {
            try {
                return PrecisionVariant{f.template operator()<Small>(s)};
            }
            catch (InvalidNode const&) {
                return PrecisionVariant{f.template operator()<Big>(s)};
            }
        }

        template<typename F>
        std::expected<PrecisionVariant, datatypes::DynamicError> apply_op(PrecisionVariant const& other, F f) const {
            namespace dtl = dice::template_library;

            auto call = [&]<typename T>(const T& a, const T& b, T& r) {
                if constexpr (requires (const T& c, const T& d, F g) { g(c, d); }) {
                    auto v = f(a, b);
                    if (v.has_value()) {
                        r = *v;
                        return false;
                    }
                    return true;
                }
                else {
                    return f(a, b, r);
                }
            };

            if (dtl::holds_alternative<Small>(value_) && dtl::holds_alternative<Small>(other.value_)) {
                Small r;
                if (!call(dtl::get<Small>(value_), dtl::get<Small>(other.value_), r)) {
                    return PrecisionVariant{r};
                }
            }

            Big this_conv;
            Big other_conv;

            Big r;
            if (call(convert(*this, this_conv), convert(other, other_conv), r)) [[unlikely]] {
                return std::unexpected(datatypes::DynamicError::OverOrUnderFlow);
            }
            return PrecisionVariant{r};
        }

        auto operator<=>(int z) const noexcept {
            return dice::template_library::visit([&]<typename T>(const T& v) {
                return v <=> T{z};
            }, value_);
        }
        bool operator==(int z) const noexcept {
            return dice::template_library::visit([&]<typename T>(const T& v) {
               return v == T{z};
           }, value_);
        }
        auto operator<=>(const PrecisionVariant & other) const {
            namespace dtl = dice::template_library;

            if (dtl::holds_alternative<Small>(value_) && dtl::holds_alternative<Small>(other.value_)) {
                return dtl::get<Small>(value_) <=> dtl::get<Small>(other.value_);
            }
            if (dtl::holds_alternative<Big>(value_) && dtl::holds_alternative<Big>(other.value_)) {
                return dtl::get<Big>(value_) <=> dtl::get<Big>(other.value_);
            }

            Big this_conv;
            Big other_conv;

            return convert(*this, this_conv) <=> convert(other, other_conv);
        }
        [[nodiscard]] bool operator==(const PrecisionVariant& b) const {
            return (*this <=> b) == std::partial_ordering::equivalent;
        }

        friend auto operator <=>(const Small &a, const PrecisionVariant& b) {
            return PrecisionVariant{a} <=> b;
        }
        friend auto operator <=>(const PrecisionVariant &a, const Small& b) {
            return a <=> PrecisionVariant{b};
        }
        friend bool operator==(const Small &a, const PrecisionVariant& b) {
            return (a <=> b) == std::partial_ordering::equivalent;
        }
        friend bool operator==(const PrecisionVariant &a, const Small& b) {
            return (a <=> b) == std::partial_ordering::equivalent;
        }
    };

    template<typename Small, typename Big>
    std::ostream &operator<<(std::ostream &os, const PrecisionVariant<Small, Big> &value) {
        dice::template_library::visit([&]<typename T>(T const &v) {
            if constexpr (std::same_as<T, Int128>) {
                os << rdf4cpp::to_string(v);
            }
            else {
                os << v;
            }
        }, value);
        return os;
    }

    template<typename T>
    concept IsPrecisionVariant = std::same_as<T, PrecisionVariant<typename T::small_type, typename T::big_type>>;
}

#ifndef DOXYGEN_PARSER
template<typename Policy, typename Small, typename Big>
struct dice::hash::dice_hash_overload<Policy, rdf4cpp::util::PrecisionVariant<Small, Big>> {
    static size_t dice_hash(rdf4cpp::util::PrecisionVariant<Small, Big> const &x) noexcept {
        auto idx = dice::template_library::holds_alternative<Big>(x);
        return dice::template_library::visit([&]<typename T>(const T& v) {
            return dice::hash::dice_hash_templates<Policy>::dice_hash(std::tie(idx, v));
        }, x);
    }
};

template<typename Small, typename Big>
struct std::hash<rdf4cpp::util::PrecisionVariant<Small, Big>> {
    size_t operator()(rdf4cpp::util::PrecisionVariant<Small, Big> const &r) const {
        return dice::hash::dice_hash_templates<dice::hash::Policies::wyhash>::dice_hash(r);
    }
};
#endif

/**
 * numeric_limits of a PrecisionVariant are the numeric_limits of its big_type,
 * because every value of a PrecisionVariant is representable by its big_type.
 */
template<typename Small, typename Big>
struct std::numeric_limits<rdf4cpp::util::PrecisionVariant<Small, Big>> : std::numeric_limits<Big> {
private:
    using PV = rdf4cpp::util::PrecisionVariant<Small, Big>;
    using Base = std::numeric_limits<Big>;

public:
    static PV min() { return PV{Base::min()}; }
    static PV max() { return PV{Base::max()}; }
    static PV lowest() { return PV{Base::lowest()}; }
    static PV epsilon() { return PV{Base::epsilon()}; }
    static PV round_error() { return PV{Base::round_error()}; }
    static PV infinity() { return PV{Base::infinity()}; }
    static PV quiet_NaN() { return PV{Base::quiet_NaN()}; } // NOLINT(*-identifier-naming)
    static PV signaling_NaN() { return PV{Base::signaling_NaN()}; } // NOLINT(*-identifier-naming)
    static PV denorm_min() { return PV{Base::denorm_min()}; }
};

#endif // RDF4CPP_PRECISIONVARIANT_HPP
