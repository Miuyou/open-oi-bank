#include <bits/stdc++.h>
using namespace std;
const int N = 200010, P = 1009;
int inv[P], a[N];
int main()
{
    int n, k;
    cin >> n >> k;
    inv[1] = 1;
    for (int i = 2; i < P; ++i)
        inv[i] = P - P / i * inv[P % i] % P;
    int cnt = 0, prod = 1, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int p, q;
        cin >> p >> q;
        a[i] = p * inv[q] % P;
        if (a[i])
            prod = prod * a[i] % P;
        else
            ++cnt;
        if (i > k)
        {
            int x = a[i - k];
            if (x)
                prod = prod * inv[x] % P;
            else
                --cnt;
        }
        if (i >= k && !cnt)
            ans = (ans + (1 + P - a[i - k]) * prod) % P;
    }
    cout << ans;
}
