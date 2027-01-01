#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long a[N];
int st[N], top;
long long cross(int x, int y, int z)
{
    return (y - x) * (a[z] - a[x]) - (z - x) * (a[y] - a[x]);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        while (top >= 2 && cross(st[top - 1], st[top], i) >= 0)
            --top;
        st[++top] = i;
    }
    long long ans = 0;
    int cnt = 0;
    for (int j = 1; j < top; ++j)
    {
        int l = st[j], r = st[j + 1];
        for (int i = l; i < r; ++i)
        {
            long long p = (r - i) * a[l] + (i - l) * a[r];
            long long h = (p + r - l - 1) / (r - l);
            ans += h - a[i];
            if (h > a[i])
                ++cnt;
        }
    }
    cout << ans << " " << cnt;
}
