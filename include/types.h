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

using OId = uint64_t;
using Ts = uint64_t;
using P = int64_t;
using Q = uint32_t;
using Sym = uint32_t;

enum class Side : uint8_t { Buy, Sell };
enum class OrdTy : uint8_t { Limit };
enum class Tif : uint8_t { Gfd, Ioc };

struct Ord {
    OId oId{};
    Sym s{};
    Side sd{};
    OrdTy ty{OrdTy::Limit};
    Tif tif{Tif::Gfd};
    P p{};
    Q q{};
    Ts ts{};
};

struct Trd {
    OId bId{};
    OId aId{};
    Sym s{};
    P p{};
    Q q{};
    Ts ts{};
};

enum class AddRs : uint8_t {
    Ok,
    Full,
    BadQty,
    TrdFull, // trade buffer filled while the order could still match; the rest is cancelled
};

enum class CxlRs : uint8_t {
    Ok,
    NotFound,
};

} // namespace ome
