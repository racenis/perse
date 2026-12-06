#ifndef PERSE_CPP_HOOKS
#define PERSE_CPP_HOOKS

#include <utility>
#include <type_traits>
#include <variant>
#include <vector>

#include "widget.h"

namespace perse {

void SetContext(std::string);

std::pair<int, std::function<void(int)>> UseState(int);
std::pair<bool, std::function<void(bool)>> UseState(bool);
std::pair<std::string, std::function<void(std::string)>> UseState(std::string);
std::pair<void*, std::function<void(void*)>> UseStateDeletablePtr(void*, void (*destr)(void*));

template <typename T>
std::enable_if_t<
    !std::is_same_v<std::decay_t<T>, int> &&
    !std::is_same_v<std::decay_t<T>, bool> &&
    !std::is_same_v<std::decay_t<T>, std::string>,
    std::pair</*const*/ T/*&*/, std::function<void(T)>>
>
UseState(T initial_value) {
    void* ptr = new T(std::move(initial_value));
    auto [value, setter] = UseStateDeletablePtr(ptr, [](void* p){ delete (T*)p; });
    return {*(T*)value, [setter](T new_value) -> void {
        void* ptr = new T(std::move(new_value));
        setter(ptr);
    }};
}

using any_value = std::variant<int, float, bool, std::string>;
any_value UseMemoAny(std::function<any_value()>, std::vector<any_value>);

template<class F, std::enable_if_t<std::is_same_v<std::invoke_result_t<F&>, int>, int> = 0>
int UseMemo(F&& f, std::vector<any_value> values) {
	return std::get<int>(UseMemoAny(f, values));
}

template<class F, std::enable_if_t<std::is_same_v<std::invoke_result_t<F&>, float>, float> = 0>
float UseMemo(F&& f, std::vector<any_value> values) {
	return std::get<float>(UseMemoAny(f, values));
}

template<class F, std::enable_if_t<std::is_same_v<std::invoke_result_t<F&>, bool>, bool> = 0>
bool UseMemo(F&& f, std::vector<any_value> values) {
	return std::get<bool>(UseMemoAny(f, values));
}

template<class F, std::enable_if_t<std::is_same_v<std::invoke_result_t<F&>, std::string>, std::string> = 0>
std::string UseMemo(F&& f, std::vector<any_value> values) {
	return std::get<std::string>(UseMemoAny(f, values));
}

}

#endif // PERSE_CPP_HOOKS