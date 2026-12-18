#ifndef RDF4CPP_LITERALBACKENDHANDLE_HPP
#define RDF4CPP_LITERALBACKENDHANDLE_HPP

#include <rdf4cpp/Assert.hpp>
#include <rdf4cpp/storage/identifier/NodeBackendID.hpp>

#include <dice/hash.hpp>
#include <dice/template-library/overloaded.hpp>

#include <any>
#include <cmath>
#include <limits>
#include <string_view>

namespace rdf4cpp::storage::view {

struct LexicalFormLiteralBackendView {
    identifier::NodeBackendID datatype_id;
    std::string_view lexical_form;
    std::string_view language_tag;
    bool needs_escape;

    bool operator==(LexicalFormLiteralBackendView const &other) const noexcept = default;
    [[nodiscard]] size_t hash() const noexcept;
};

struct ValueLiteralBackendView {
    identifier::LiteralType datatype;
    std::any value;

    // the same rules as hash: all NaNs are one value, 0.0 and -0.0 are two values
    template<typename T>
    [[nodiscard]] static bool value_eq(T const &lhs, T const &rhs) noexcept {
        using nl = std::numeric_limits<T>;
        if constexpr (nl::has_quiet_NaN || nl::has_signaling_NaN) {
            using std::isnan, std::signbit;
            return isnan(lhs) ? isnan(rhs) : (lhs == rhs && signbit(lhs) == signbit(rhs));
        } else {
            return lhs == rhs;
        }
    }

    template<datatypes::FixedIdLiteralDatatype Contained>
    [[nodiscard]] bool eq(typename Contained::cpp_type const &other) const noexcept {
        RDF4CPP_ASSERT(Contained::fixed_id == datatype);
        return value_eq(std::any_cast<typename Contained::cpp_type const &>(value), other);
    }

    template<datatypes::FixedIdLiteralDatatype Contained>
    [[nodiscard]] size_t hash() const noexcept {
        RDF4CPP_ASSERT(Contained::fixed_id == datatype);
        auto const &self_val = std::any_cast<typename Contained::cpp_type const &>(value);

        using nl = std::numeric_limits<typename Contained::cpp_type>;
        using hasher = dice::hash::dice_hash_templates<::dice::hash::Policies::wyhash>;

        if constexpr (nl::has_quiet_NaN || nl::has_signaling_NaN) {
            using std::isnan;
            if (isnan(self_val)) {
                // eq treats all NaNs as equal, so they must have the same hash (use canonical nan repr)
                return hasher::dice_hash(nl::quiet_NaN());
            }
        }

        return hasher::dice_hash(self_val);
    }
};

/**
 * A LiteralBackendView is either a LexicalFormLiteralBackendView
 * or a ValueLiteralBackendView.
 */
struct LiteralBackendView {
private:
    std::variant<LexicalFormLiteralBackendView, ValueLiteralBackendView> inner;

    template<typename Self, typename ...Fs>
    static decltype(auto) visit_impl(Self &&self, Fs &&...fs) {
        return std::visit(dice::template_library::overloaded{std::forward<Fs>(fs)...}, std::forward<Self>(self).inner);
    }
public:
    LiteralBackendView(ValueLiteralBackendView const &any);
    LiteralBackendView(ValueLiteralBackendView &&any) noexcept;
    LiteralBackendView(LexicalFormLiteralBackendView const &lexical) noexcept;

    [[nodiscard]] bool is_lexical() const noexcept;
    [[nodiscard]] bool is_value() const noexcept;

    [[nodiscard]] LexicalFormLiteralBackendView const &get_lexical() const;
    [[nodiscard]] ValueLiteralBackendView const &get_value() const &;
    [[nodiscard]] ValueLiteralBackendView &&get_value() &&;

    template<typename ...Fs>
    decltype(auto) visit(Fs &&...fs) const & {
        return visit_impl(*this, std::forward<Fs>(fs)...);
    }

    template<typename ...Fs>
    decltype(auto) visit(Fs &&...fs) & {
        return visit_impl(*this, std::forward<Fs>(fs)...);
    }

    template<typename ...Fs>
    decltype(auto) visit(Fs &&...fs) && {
        return visit_impl(std::move(*this), std::forward<Fs>(fs)...);
    }

    template<typename ...Fs>
    decltype(auto) visit(Fs &&...fs) const && {
        return visit_impl(*this, std::forward<Fs>(fs)...);
    }
};

}  // namespace rdf4cpp::storage::view

#endif  //RDF4CPP_LITERALBACKENDHANDLE_HPP
