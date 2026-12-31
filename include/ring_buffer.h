#pragma once

#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define ld long double
#define nl "\n"
#define f(i, m, n) for (int i = m; i <= n; i++)
#define rf(i, m, n) for (int i = m; i >= n; i--)
#define rep(i, n) for (int i = 0; i < (n); ++i)
#define rrep(i, n) for (int i = (n)-1; i >= 0; --i)
#define mod 1000000007
#define imx INT_MAX
#define imn INT_MIN
#define lmx LONG_MAX
#define lmn LONG_MIN
#define PI 3.141592653589793238462
#define set_bits __builtin_popcountll
#define pb push_back
#define eb emplace_back
#define mp make_pair
#define mt make_tuple
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) (int)(x).size()
#define ff first
#define ss second
#define pq(v) priority_queue<v>
#define minpq(v) priority_queue<v, vector<v>, greater<v>>
#define msb(mask) (63-__builtin_clzll(mask))
#define lsb(mask) __builtin_ctzll(mask)

using vi = vector<int>;
using vll = vector<ll>;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

namespace ome {

// Apple Silicon uses 128-byte cache lines; most other CPUs use 64.
#if defined(__APPLE__) && defined(__aarch64__)
inline constexpr size_t CacheLine = 128;
#else
inline constexpr size_t CacheLine = 64;
#endif

template <class T, size_t N>
class RingBuffer {
    static_assert(N > 1);
    static_assert((N & (N - 1)) == 0);

    struct alignas(CacheLine) Cell {
        T v{};
    };

    alignas(CacheLine) atomic<size_t> w_{};
    alignas(CacheLine) atomic<size_t> r_{};
    alignas(CacheLine) array<Cell, N> d_{};

public:
    RingBuffer() = default;
    RingBuffer(const RingBuffer&) = delete;
    RingBuffer& operator=(const RingBuffer&) = delete;

    [[nodiscard]] bool push(const T& x) noexcept {
        size_t w = w_.load(memory_order_relaxed);
        size_t n = (w + 1) & (N - 1);
        if (n == r_.load(memory_order_acquire)) return false;
        d_[w].v = x;
        w_.store(n, memory_order_release);
        return true;
    }

    [[nodiscard]] bool pop(T& x) noexcept {
        size_t r = r_.load(memory_order_relaxed);
        if (r == w_.load(memory_order_acquire)) return false;
        x = d_[r].v;
        r_.store((r + 1) & (N - 1), memory_order_release);
        return true;
    }

    [[nodiscard]] bool empty() const noexcept {
        return r_.load(memory_order_relaxed) == w_.load(memory_order_acquire);
    }

    [[nodiscard]] bool full() const noexcept {
        size_t w = w_.load(memory_order_relaxed);
        return ((w + 1) & (N - 1)) == r_.load(memory_order_acquire);
    }
};

} // namespace ome
