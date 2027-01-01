#include <bits/stdc++.h>
using namespace std;
int main()
{
    int w, n, k;
    cin >> w >> n >> k;
    long long a = 0, b = (1LL << w) - 1;
    for (int i = 1; i <= n; ++i)
    {
        char op;
        long long v;
        cin >> op >> v;
        if (op == '&')
            a &= v, b &= v;
        if (op == '|')
            a |= v, b |= v;
        if (op == '^')
            a ^= v, b ^= v;
    }
    pair<long long, int> p[61];
    for (int i = 0; i < w; ++i)
    {
        long long bit = 1LL << i;
        p[i] = {(a & bit) - (b & bit), i};
    }
    sort(p, p + w);
    long long x = 0;
    for (int i = 0; i < k; ++i)
    {
        a -= p[i].first;
        x |= 1LL << p[i].second;
    }
    cout << a << " " << x;
}
