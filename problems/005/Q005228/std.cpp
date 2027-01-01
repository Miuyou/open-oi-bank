#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, q, b, a[N], nxt[N], cnt[N];
long long s[N];
void build(int i)
{
    int j = i + a[i];
    if (j > n || (j - 1) / b != (i - 1) / b)
    {
        nxt[i] = j;
        cnt[i] = 1;
        s[i] = i;
    }
    else
    {
        nxt[i] = nxt[j];
        cnt[i] = cnt[j] + 1;
        s[i] = s[j] + i;
    }
}
int main()
{
    cin >> n >> q;
    b = sqrt(n);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = n; i; --i)
        build(i);
    while (q--)
    {
        int t, x;
        cin >> t >> x;
        if (t == 1)
        {
            cin >> a[x];
            int l = (x - 1) / b * b + 1;
            for (int i = x; i >= l; --i)
                build(i);
        }
        else
        {
            int k = 0;
            long long ans = 0;
            for (int i = x; i <= n; i = nxt[i])
            {
                k += cnt[i];
                ans += s[i];
            }
            cout << k << ' ' << ans << '\n';
        }
    }
}
