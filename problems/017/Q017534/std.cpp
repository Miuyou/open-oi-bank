#include <bits/stdc++.h>
using namespace std;
const int N = 200001;
using bits = bitset<N>;
bits shift(const bits &f, int d)
{
    return d >= 0 ? f << d : f >> (-d);
}
int main()
{
    int n, m, s;
    cin >> n >> m >> s;
    bits f, g, all;
    f[s] = 1;
    all.set();
    bits valid = all >> (N - 1 - m);
    while (n--)
    {
        int a, b, l, r;
        cin >> a >> b >> l >> r;
        bits x = (shift(f, a) | shift(f, b)) & valid;
        bits y = (shift(g, a) | shift(g, b)) & valid;
        bits mask = (all << l) & (all >> (N - 1 - r));
        f = x & ~mask;
        g = (y & ~mask) | (x & mask);
    }
    cout << g.count();
}
