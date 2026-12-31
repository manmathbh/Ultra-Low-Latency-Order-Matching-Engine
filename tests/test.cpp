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

static ome::Ord ord(ome::OId id, ome::Side sd, ome::P p, ome::Q q, ome::Tif tif = ome::Tif::Gfd) {
    return {id, 1, sd, ome::OrdTy::Limit, tif, p, q, 0};
}

// IOC: fill what is possible now, never rest the remainder
static void ioc() {
    ome::MatchingEngine<16, 8> me;
    array<ome::Trd, 8> tr{};
    size_t tn{};

    assert(me.add(ord(1, ome::Side::Buy, 100, 5, ome::Tif::Ioc), tr, tn) == ome::AddRs::Ok);
    assert(tn == 0);
    assert(me.bidN() == 0);

    me.add(ord(2, ome::Side::Sell, 100, 2), tr, tn);
    me.add(ord(3, ome::Side::Sell, 102, 2), tr, tn);
    assert(me.add(ord(4, ome::Side::Buy, 101, 5, ome::Tif::Ioc), tr, tn) == ome::AddRs::Ok);
    assert(tn == 1);
    assert(tr[0].aId == 2);
    assert(tr[0].q == 2);
    assert(me.bidN() == 0);
    assert(me.askN() == 1);

    me.add(ord(5, ome::Side::Buy, 99, 3), tr, tn);
    assert(me.add(ord(6, ome::Side::Sell, 99, 4, ome::Tif::Ioc), tr, tn) == ome::AddRs::Ok);
    assert(tn == 1);
    assert(tr[0].bId == 5);
    assert(tr[0].q == 3);
    assert(me.bidN() == 0);
    assert(me.askN() == 1);
}

// Filling the trade buffer must not leave a crossed book
static void trd_full() {
    array<ome::Trd, 2> tr{};
    size_t tn{};

    for (ome::Side sd : {ome::Side::Buy, ome::Side::Sell}) {
        for (ome::Tif tif : {ome::Tif::Gfd, ome::Tif::Ioc}) {
            ome::Side opp = sd == ome::Side::Buy ? ome::Side::Sell : ome::Side::Buy;
            ome::MatchingEngine<16, 2> me;
            f(i, 1, 3) me.add(ord(static_cast<ome::OId>(i), opp, 100, 1), tr, tn);
            assert(me.add(ord(9, sd, 100, 3, tif), tr, tn) == ome::AddRs::TrdFull);
            assert(tn == 2);
            assert(me.bidN() + me.askN() == 1);
            assert(me.cancel(3) == ome::CxlRs::Ok);
        }
    }

    // Buffer full, but the next price does not cross: the remainder rests as usual
    ome::MatchingEngine<16, 2> me;
    me.add(ord(1, ome::Side::Sell, 100, 1), tr, tn);
    me.add(ord(2, ome::Side::Sell, 100, 1), tr, tn);
    me.add(ord(3, ome::Side::Sell, 105, 1), tr, tn);
    assert(me.add(ord(4, ome::Side::Buy, 100, 3), tr, tn) == ome::AddRs::Ok);
    assert(tn == 2);
    assert(me.bidN() == 1);
    assert(me.askN() == 1);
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
    ioc();
    trd_full();
    rb_fifo();
    cout << "tests=pass" << nl;
    return 0;
}
