#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long d[N], mul[N];
int main()
{
    int n;
    long long m, s, t;
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= n; ++i)
    {
        char op;
        long long x;
        cin >> op >> x;
        long long old = s;
        if (op == 'A')
            s = (s + x) % m;
        else
            s = s * x % m;
        d[i] = s - old;
        mul[i] = op == 'M' ? x : 1;
    }
    long long p = 1;
    int ans = 0;
    for (int i = n; i >= 1; --i)
    {
        if ((s - t - d[i] * p) % m == 0)
            ++ans;
        p = p * mul[i] % m;
    }
    cout << ans;
}
