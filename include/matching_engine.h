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

#include "types.h"

namespace ome {

template <size_t N, size_t M>
class MatchingEngine {
    static_assert(N > 0);
    static_assert(M > 0);

    array<Ord, N> b_{};
    array<Ord, N> a_{};
    size_t bn_{};
    size_t an_{};
    Ts ts_{};

    static constexpr bool crs(const Ord& x, const Ord& y) noexcept {
        return x.sd == Side::Buy ? x.p >= y.p : x.p <= y.p;
    }

    static constexpr bool btr(const Ord& x, const Ord& y) noexcept {
        return x.p > y.p || (x.p == y.p && x.ts < y.ts);
    }

    static constexpr bool atr(const Ord& x, const Ord& y) noexcept {
        return x.p < y.p || (x.p == y.p && x.ts < y.ts);
    }

    static constexpr bool best(const array<Ord, N>& v, size_t n, Side sd, Sym s, size_t& ix) noexcept {
        bool ok = false;
        int nn = static_cast<int>(n);
        rep(i, nn) {
            if (v[i].s != s) continue;
            if (!ok || (sd == Side::Buy ? btr(v[i], v[ix]) : atr(v[i], v[ix]))) {
                ix = static_cast<size_t>(i);
                ok = true;
            }
        }
        return ok;
    }

    static constexpr void del(array<Ord, N>& v, size_t& n, size_t ix) noexcept {
        v[ix] = v[n - 1];
        --n;
    }

public:
    MatchingEngine() = default;
    MatchingEngine(const MatchingEngine&) = delete;
    MatchingEngine& operator=(const MatchingEngine&) = delete;

    [[nodiscard]] constexpr size_t bidN() const noexcept { return bn_; }
    [[nodiscard]] constexpr size_t askN() const noexcept { return an_; }

    AddRs add(Ord o, array<Trd, M>& tr, size_t& tn) noexcept {
        tn = 0;
        if (o.q == 0) return AddRs::BadQty;
        o.ts = ++ts_;

        auto& opp = o.sd == Side::Buy ? a_ : b_;
        auto& on = o.sd == Side::Buy ? an_ : bn_;

        while (o.q && on && tn < M) {
            size_t ix = 0;
            bool ok = best(opp, on, o.sd == Side::Buy ? Side::Sell : Side::Buy, o.s, ix);
            if (!ok) break;
            Ord& r = opp[ix];
            if (!crs(o, r)) break;

            Q q = o.q < r.q ? o.q : r.q;
            tr[tn++] = o.sd == Side::Buy
                ? Trd{o.oId, r.oId, o.s, r.p, q, ts_}
                : Trd{r.oId, o.oId, o.s, r.p, q, ts_};
            o.q -= q;
            r.q -= q;
            if (r.q == 0) del(opp, on, ix);
        }

        // The trade buffer is full. If the order could still match, cancel the rest:
        // resting it would leave a crossed book (best bid >= best ask).
        if (o.q && on && tn == M) {
            size_t ix = 0;
            if (best(opp, on, o.sd == Side::Buy ? Side::Sell : Side::Buy, o.s, ix) && crs(o, opp[ix])) {
                return AddRs::TrdFull;
            }
        }

        if (o.q == 0 || o.tif == Tif::Ioc) return AddRs::Ok;

        auto& own = o.sd == Side::Buy ? b_ : a_;
        auto& n = o.sd == Side::Buy ? bn_ : an_;
        if (n == N) return AddRs::Full;
        own[n++] = o;
        return AddRs::Ok;
    }

    CxlRs cancel(OId oId) noexcept {
        int bnn = static_cast<int>(bn_);
        rep(i, bnn) {
            if (b_[i].oId == oId) {
                del(b_, bn_, static_cast<size_t>(i));
                return CxlRs::Ok;
            }
        }

        int ann = static_cast<int>(an_);
        rep(i, ann) {
            if (a_[i].oId == oId) {
                del(a_, an_, static_cast<size_t>(i));
                return CxlRs::Ok;
            }
        }

        return CxlRs::NotFound;
    }
};

} // namespace ome
