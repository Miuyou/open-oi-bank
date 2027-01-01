#include <bits/stdc++.h>
using namespace std;
const int N = 200005, P = 998244353;
int n, pw[60], inv[60];
long long a[N], x;
int main()
{
    cin >> n >> x;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    pw[0] = inv[0] = 1;
    for (int i = 1; i < 60; ++i)
    {
        pw[i] = 2LL * pw[i - 1] % P;
        inv[i] = 1LL * inv[i - 1] * ((P + 1) / 2) % P;
    }
    int ans = 0;
    bool alive = true;
    for (int t = 59; t >= 0; --t)
    {
        long long u = 1LL << t;
        int even = 1, odd = 0, prod = 1, cnt = 0;
        for (int i = 1; i <= n; ++i)
        {
            if (a[i] >= u)
            {
                int b = (a[i] - u + 1) % P;
                int ne = (1LL * even * pw[t] + 1LL * odd * b) % P;
                int no = (1LL * odd * pw[t] + 1LL * even * b) % P;
                even = ne;
                odd = no;
                prod = 1LL * prod * b % P;
                cnt++;
                a[i] -= u;
            }
            else
            {
                int b = (a[i] + 1) % P;
                even = 1LL * even * b % P;
                odd = 1LL * odd * b % P;
                prod = 1LL * prod * b % P;
            }
        }
        int bit = x >> t & 1;
        bool same = (cnt & 1) == bit;
        int all = bit ? odd : even;
        int covered = (all - (same ? prod : 0) + P) % P;
        ans = (ans + 1LL * covered * inv[t]) % P;
        if (!same)
        {
            alive = false;
            break;
        }
    }
    if (alive)
        ans = (ans + 1) % P;
    cout << ans << '\n';
    return 0;
}
