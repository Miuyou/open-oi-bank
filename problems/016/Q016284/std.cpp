#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], s[N], b[N], cnt;
long long ans;
void update(int j, int v)
{
    if (s[j] < b[j])
    {
        cnt += v;
        ans += 1LL * v * (b[j] - s[j]);
    }
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s[i] = a[i];
    }
    sort(s + 1, s + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> b[i];
        update(i, 1);
    }
    while (q--)
    {
        int i, d, j;
        cin >> i >> d;
        if (d == 1)
            j = upper_bound(s + 1, s + n + 1, a[i]) - s - 1;
        else
            j = lower_bound(s + 1, s + n + 1, a[i]) - s;
        update(j, -1);
        a[i] += d;
        s[j] += d;
        update(j, 1);
        cout << cnt << " " << ans << "\n";
    }
}
