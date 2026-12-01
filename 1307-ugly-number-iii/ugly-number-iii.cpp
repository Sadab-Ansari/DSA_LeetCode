class Solution {
public:
    using ll = long long;
    const ll CAP = 2e9 + 1;   // any lcm above the max answer contributes 0

    ll lcmCap(ll x, ll y) {
        ll g = std::gcd(x, y);
        ll v = x / g;
        if (v > CAP / y) return CAP;   // would overflow / exceed range
        return min(v * y, CAP);
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        ll ab = lcmCap(a, b), ac = lcmCap(a, c), bc = lcmCap(b, c);
        ll abc = lcmCap(ab, c);

        auto count = [&](ll x) {
            return x / a + x / b + x / c - x / ab - x / ac - x / bc + x / abc;
        };

        ll lo = 1, hi = 2e9;
        while (lo < hi) {
            ll mid = lo + (hi - lo) / 2;
            if (count(mid) >= n) hi = mid;
            else lo = mid + 1;
        }
        return (int)lo;
    }
};