#pragma once

#include <array>
#include <concepts>
#include <cstddef>
#include <type_traits>
#include <utility>

namespace qcore::primitives {

    template <typename T>
    concept RingElement = std::is_trivially_copyable_v<T> && std::default_initializable<T>;

    template <std::size_t N>
    concept PowerOfTwo = (N > 0) && ((N & (N - 1)) == 0);

    template <RingElement T, std::size_t N>
        requires PowerOfTwo<N>
    class PlainRing {
    private:
        std::array<T, N> m_data{};
        std::size_t m_head = 0;
        std::size_t m_tail = 0;

    public:
        static constexpr std::size_t capacity() noexcept { return N; }
        constexpr std::size_t size() const noexcept { return m_tail - m_head; }
        constexpr bool empty() const noexcept { return m_head == m_tail; }
        constexpr bool full() const noexcept { return size() == N; }

        // Producer: preserve lvalue
        constexpr bool try_push(const T& value) noexcept {
            if (full()) return false;
            m_data[m_tail & (N - 1)] = value;
            ++m_tail;
            return true;
        }

        // Producer: take disposable value / rvalue
        constexpr bool try_push(T&& value) noexcept {
            if (full()) return false;
            m_data[m_tail & (N - 1)] = std::move(value);
            ++m_tail;
            return true;
        }

        // Consumer
        constexpr bool try_pop(T& out) noexcept {
            if (empty()) return false;
            out = std::move(m_data[m_head & (N - 1)]);
            ++m_head;
            return true;
        }
    };

} // namespace qcore::primitives