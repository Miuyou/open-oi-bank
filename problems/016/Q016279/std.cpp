#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int a[N];
long long s[N], f[N];
int main()
{
    int n, q;
    cin >> n >> q;
    vector<int> v;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        v.push_back(a[i]);
    }
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    int m = v.size();
    long long total = 0;
    for (int j = 1; j <= n; ++j)
    {
        int p = lower_bound(v.begin(), v.end(), a[j]) - v.begin() + 1;
        long long t = total;
        for (int i = p; i; i -= i & -i)
            t -= s[i];
        f[p] += t * (n - j + 1);
        for (int i = p; i <= m; i += i & -i)
            s[i] += j;
        total += j;
    }
    for (int i = 1; i <= m; ++i)
        f[i] += f[i - 1];
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        int l = lower_bound(v.begin(), v.end(), x) - v.begin();
        int r = upper_bound(v.begin(), v.end(), y) - v.begin();
        cout << f[r] - f[l] << "\n";
    }
}
