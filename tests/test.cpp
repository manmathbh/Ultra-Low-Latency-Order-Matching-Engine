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

static void px_time() {
    ome::MatchingEngine<16, 8> me;
    array<ome::Trd, 8> tr{};
    size_t tn{};

    me.add({1, 1, ome::Side::Sell, ome::OrdTy::Limit, ome::Tif::Gfd, 101, 1, 0}, tr, tn);
    me.add({2, 1, ome::Side::Sell, ome::OrdTy::Limit, ome::Tif::Gfd, 100, 1, 0}, tr, tn);
    me.add({3, 1, ome::Side::Buy, ome::OrdTy::Limit, ome::Tif::Gfd, 101, 2, 0}, tr, tn);

    assert(tn == 2);
    assert(tr[0].aId == 2);
    assert(tr[0].p == 100);
    assert(tr[1].aId == 1);
    assert(tr[1].p == 101);
    assert(me.bidN() == 0);
    assert(me.askN() == 0);
}

static void partial() {
    ome::MatchingEngine<16, 8> me;
    array<ome::Trd, 8> tr{};
    size_t tn{};

    me.add({1, 1, ome::Side::Sell, ome::OrdTy::Limit, ome::Tif::Gfd, 100, 5, 0}, tr, tn);
    me.add({2, 1, ome::Side::Buy, ome::OrdTy::Limit, ome::Tif::Gfd, 100, 2, 0}, tr, tn);

    assert(tn == 1);
    assert(tr[0].q == 2);
    assert(me.bidN() == 0);
    assert(me.askN() == 1);
}

static void sym_iso() {
    ome::MatchingEngine<16, 8> me;
    array<ome::Trd, 8> tr{};
    size_t tn{};

    me.add({1, 1, ome::Side::Sell, ome::OrdTy::Limit, ome::Tif::Gfd, 100, 1, 0}, tr, tn);
    me.add({2, 2, ome::Side::Buy, ome::OrdTy::Limit, ome::Tif::Gfd, 101, 1, 0}, tr, tn);

    assert(tn == 0);
    assert(me.bidN() == 1);
    assert(me.askN() == 1);
}

static void cxl() {
    ome::MatchingEngine<16, 8> me;
    array<ome::Trd, 8> tr{};
    size_t tn{};

    me.add({1, 1, ome::Side::Buy, ome::OrdTy::Limit, ome::Tif::Gfd, 99, 1, 0}, tr, tn);
    assert(me.cancel(1) == ome::CxlRs::Ok);
    assert(me.cancel(1) == ome::CxlRs::NotFound);
    assert(me.bidN() == 0);
}

static void rb_fifo() {
    ome::RingBuffer<int, 8> rb;
    int x{};

    rep(i, 7) assert(rb.push(i));
    assert(!rb.push(7));
    rep(i, 7) {
        assert(rb.pop(x));
        assert(x == i);
    }
    assert(!rb.pop(x));
}

int main() {
    px_time();
    partial();
    sym_iso();
    cxl();
    rb_fifo();
    cout << "tests=pass" << nl;
    return 0;
}
