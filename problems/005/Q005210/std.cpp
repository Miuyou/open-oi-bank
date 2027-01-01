#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], w[N], id[N], c[N];
bool cmp(int i, int j)
{
    return a[i] < a[j];
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        id[i] = i;
    }
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    sort(id + 1, id + n + 1, cmp);
    int sum = 0;
    long long ans = 0;
    for (int l = 1, r; l <= n; l = r)
    {
        r = l;
        while (r <= n && a[id[r]] == a[id[l]])
            ++r;
        for (int i = l; i < r; ++i)
        {
            int x = 0;
            for (int j = id[i]; j; j -= j & -j)
                x += c[j];
            ans += 1LL * x * (sum - x);
        }
        for (int i = l; i < r; ++i)
        {
            sum += w[id[i]];
            for (int j = id[i]; j <= n; j += j & -j)
                c[j] += w[id[i]];
        }
    }
    cout << ans;
}
