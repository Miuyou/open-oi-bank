#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int r[N], c[N], lg[N];
long long s[N];
pair<int, int> a[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 2; i <= n; i *= 2)
        lg[i] = lg[i / 2] + 1;
    for (int i = 0; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        a[i] = {x, y};
        ++r[x];
        ++c[y];
    }
    sort(a, a + n);
    for (int i = 0; i < n;)
    {
        int j = i + 1;
        while (j < n && a[j] == a[i])
            ++j;
        auto [x, y] = a[i];
        s[x] += 1LL * (j - i) * (lg[n] + lg[j - i] - lg[r[x]] - lg[c[y]]);
        i = j;
    }
    int id = 0;
    long long ans = 0;
    for (int x = 1; x <= n; ++x)
        if (r[x])
        {
            ans += s[x];
            if (!id || s[x] * r[id] > s[id] * r[x])
                id = x;
        }
    cout << ans << " " << id;
}
