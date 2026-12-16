#ifndef RDF4CPP_BOOST_INT_HPP
#define RDF4CPP_BOOST_INT_HPP

// checked arithmetic functions returning a boolean to indicate failure
// follow the example of https://gcc.gnu.org/onlinedocs/gcc/Integer-Overflow-Builtins.html
// and return true, iff the operation failed.

#include <rdf4cpp/Int128.hpp>
#include <boost/multiprecision/cpp_int.hpp>
#include <dice/hash.hpp>


namespace rdf4cpp::util::detail {
    template<typename T>
    concept BoostInteger = std::same_as<T, boost::multiprecision::number<typename T::backend_type, T::et>> && std::numeric_limits<T>::is_integer;

    template<std::size_t min_bits, std::size_t max_bits, boost::multiprecision::cpp_integer_type sign_type, typename Alloc>
    using cpp_int_checked = boost::multiprecision::number<boost::multiprecision::cpp_int_backend<min_bits, max_bits, sign_type, boost::multiprecision::checked, Alloc>>;
    template<std::size_t min_bits, std::size_t max_bits, boost::multiprecision::cpp_integer_type sign_type, typename Alloc>
    using cpp_int_unchecked = boost::multiprecision::number<boost::multiprecision::cpp_int_backend<min_bits, max_bits, sign_type, boost::multiprecision::unchecked, Alloc>>;


    template<OverflowMode m, std::size_t min_bits, std::size_t max_bits, boost::multiprecision::cpp_integer_type sign_type, typename Alloc>
    static constexpr bool add_checked(cpp_int_checked<min_bits, max_bits, sign_type, Alloc> const &a,
                                      cpp_int_checked<min_bits, max_bits, sign_type, Alloc> const &b,
                                      cpp_int_checked<min_bits, max_bits, sign_type, Alloc> &result) noexcept {
        if constexpr (m == OverflowMode::Checked) {
            try {
                result = a + b;
            } catch (std::overflow_error const &) {
                return true;
            } catch (std::range_error const &) {
                return true;
            }
            return false;
        } else {
            using Unc = cpp_int_unchecked<min_bits, max_bits, sign_type, Alloc>;
            result = cpp_int_checked<min_bits, max_bits, sign_type, Alloc>{Unc{a} + Unc{b}};
            return false;
        }
    }

    template<OverflowMode m, std::size_t min_bits, std::size_t max_bits, boost::multiprecision::cpp_integer_type sign_type, typename Alloc>
    static constexpr bool sub_checked(cpp_int_checked<min_bits, max_bits, sign_type, Alloc> const &a,
                                      cpp_int_checked<min_bits, max_bits, sign_type, Alloc> const &b,
                                      cpp_int_checked<min_bits, max_bits, sign_type, Alloc> &result) noexcept {
        if constexpr (m == OverflowMode::Checked) {
            try {
                result = a - b;
            } catch (std::overflow_error const &) {
                return true;
            } catch (std::range_error const &) {
                return true;
            }
            return false;
        } else {
            using Unc = cpp_int_unchecked<min_bits, max_bits, sign_type, Alloc>;
            result = cpp_int_checked<min_bits, max_bits, sign_type, Alloc>{Unc{a} - Unc{b}};
            return false;
        }
    }

    template<OverflowMode m, std::size_t min_bits, std::size_t max_bits, boost::multiprecision::cpp_integer_type sign_type, typename Alloc>
    static constexpr bool mul_checked(cpp_int_checked<min_bits, max_bits, sign_type, Alloc> const &a,
                                      cpp_int_checked<min_bits, max_bits, sign_type, Alloc> const &b,
                                      cpp_int_checked<min_bits, max_bits, sign_type, Alloc> &result) noexcept {
        if constexpr (m == OverflowMode::Checked) {
            try {
                result = a * b;
            } catch (std::overflow_error const &) {
                return true;
            } catch (std::range_error const &) {
                return true;
            }
            return false;
        } else {
            using Unc = cpp_int_unchecked<min_bits, max_bits, sign_type, Alloc>;
            result = cpp_int_checked<min_bits, max_bits, sign_type, Alloc>{Unc{a} * Unc{b}};
            return false;
        }
    }

    template<OverflowMode m, std::size_t min_bits, std::size_t max_bits, boost::multiprecision::cpp_integer_type sign_type, typename Alloc>
    static constexpr bool pow_checked(cpp_int_checked<min_bits, max_bits, sign_type, Alloc> const &a,
                                      unsigned int b,
                                      cpp_int_checked<min_bits, max_bits, sign_type, Alloc> &result) noexcept {
        if constexpr (m == OverflowMode::Checked) {
            try {
                result = boost::multiprecision::pow(a, b);
            } catch (std::overflow_error const &) {
                return true;
            } catch (std::range_error const &) {
                return true;
            }
            return false;
        } else {
            using Unc = cpp_int_unchecked<min_bits, max_bits, sign_type, Alloc>;
            result = cpp_int_checked<min_bits, max_bits, sign_type, Alloc>{boost::multiprecision::pow(Unc{a}, b)};
            return false;
        }
    }

    template<std::size_t min_bits, std::size_t max_bits, boost::multiprecision::cpp_int_check_type checked, typename Alloc>
    struct MakeUnsigned<boost::multiprecision::number<boost::multiprecision::cpp_int_backend<min_bits, max_bits, boost::multiprecision::signed_magnitude, checked, Alloc>>> {
        using t = boost::multiprecision::number<boost::multiprecision::cpp_int_backend<min_bits, max_bits, boost::multiprecision::unsigned_magnitude, checked, Alloc>>;
    };


    /**
     * the same type without overflow checks (identity for everything that is not a cpp_int)
     */
    template<typename T>
    struct MakeUnchecked {
        using t = T;
    };
    template<std::size_t min_bits, std::size_t max_bits, boost::multiprecision::cpp_integer_type sign_type, boost::multiprecision::cpp_int_check_type checked, typename Alloc, boost::multiprecision::expression_template_option et>
    struct MakeUnchecked<boost::multiprecision::number<boost::multiprecision::cpp_int_backend<min_bits, max_bits, sign_type, checked, Alloc>, et>> {
        using t = boost::multiprecision::number<boost::multiprecision::cpp_int_backend<min_bits, max_bits, sign_type, boost::multiprecision::unchecked, Alloc>, et>;
    };

    /**
     * can a value of From be bigger than the maximum of To?
     * note: digits is INT_MAX for unbounded types
     */
    template<typename To, typename From>
    inline constexpr bool cast_can_overflow = std::numeric_limits<From>::digits > std::numeric_limits<To>::digits;

    /**
     * can a value of From be smaller than the minimum of To?
     * note: the minimum of signed builtin integers is -2^digits, but boost uses sign + magnitude, so its minimum is -(2^digits - 1)
     */
    template<typename To, typename From>
    inline constexpr bool cast_can_underflow = std::numeric_limits<From>::is_signed
                                               && (!std::numeric_limits<To>::is_signed
                                                   || cast_can_overflow<To, From>
                                                   || (std::numeric_limits<From>::digits == std::numeric_limits<To>::digits && IntegralExt<From> && BoostInteger<To>));

    template<OverflowMode m, typename To, typename From>
        requires (BoostInteger<To> || IntegralExt<To>) && (BoostInteger<From> || IntegralExt<From>) && (BoostInteger<To> || BoostInteger<From>)
    static constexpr bool cast_checked(From const &f, To &result) noexcept {
        if constexpr (m == OverflowMode::Checked) {
            // a limit of To is only checked if From can exceed it, so converting that limit to From cannot fail
            if constexpr (cast_can_overflow<To, From>) {
                if (f > static_cast<From>(std::numeric_limits<To>::max())) {
                    return true;
                }
            }
            if constexpr (cast_can_underflow<To, From>) {
                if (f < static_cast<From>(std::numeric_limits<To>::min())) {
                    return true;
                }
            }
            result = static_cast<To>(f);
        } else {
            result = static_cast<To>(static_cast<MakeUnchecked<To>::t>(static_cast<MakeUnchecked<From>::t>(f)));
        }
        return false;
    }
}  // namespace rdf4cpp::util::detail


template<typename Policy, typename N, boost::multiprecision::expression_template_option et>
struct dice::hash::dice_hash_overload<Policy, boost::multiprecision::number<N, et>> {
    static size_t dice_hash(boost::multiprecision::number<N, et> const &x) noexcept {
        return dice::hash::dice_hash_templates<Policy>::dice_hash(::boost::multiprecision::hash_value(x));
    }
};

namespace rdf4cpp {
    using BigInt = boost::multiprecision::checked_cpp_int;
}

namespace boost::multiprecision {
    template<rdf4cpp::util::detail::BoostInteger T>
    std::strong_ordering operator<=>(const T &lhs, const T &rhs) noexcept {
        int cmp = lhs.compare(rhs);
        if (cmp < 0) {
            return std::strong_ordering::less;
        }
        if (cmp > 0) {
            return std::strong_ordering::greater;
        }
        return std::strong_ordering::equal;
    }
}

#endif  //RDF4CPP_BOOST_INT_HPP
