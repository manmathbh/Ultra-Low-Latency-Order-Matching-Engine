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

#include "matching_engine.h"
#include "ring_buffer.h"

int main() {
    constexpr int K = 100000;
    ome::RingBuffer<ome::Ord, 16384> rb;
    ome::MatchingEngine<1024, 64> me;
    array<ome::Trd, 64> tr{};
    size_t tn{};
    size_t mt{};

    thread pt([&]() {
        f(i, 1, K) {
            ome::Ord o{
                static_cast<ome::OId>(i),
                1,
                i & 1 ? ome::Side::Sell : ome::Side::Buy,
                ome::OrdTy::Limit,
                ome::Tif::Gfd,
                i & 1 ? 100 : 101,
                1,
                0
            };
            while (!rb.push(o)) {
            }
        }
    });

    ome::Ord o{};
    rep(i, K) {
        while (!rb.pop(o)) {
        }
        me.add(o, tr, tn);
        mt += tn;
    }

    pt.join();

    cout << "trades=" << mt << nl;
    cout << "bids=" << me.bidN() << nl;
    cout << "asks=" << me.askN() << nl;
    return 0;
}
