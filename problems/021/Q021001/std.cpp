#include <bits/stdc++.h>
using namespace std;
const int N = 300010, M = 2000010;
int n, m, k, a[M], c[N], key[N], p[N], d;
bool seen[N];
int get(int i, int j)
{
    return a[(i - 1) * m + j];
}
bool cmp(int i, int j)
{
    for (int t = 1; t <= d; ++t)
    {
        int h = abs(key[t]), x = get(i, h), y = get(j, h);
        if (x != y)
            return key[t] > 0 ? x < y : x > y;
    }
    return i < j;
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= n * m; ++i)
        cin >> a[i];
    for (int i = 1; i <= k; ++i)
        cin >> c[i];
    for (int i = k; i; --i)
    {
        int h = abs(c[i]);
        if (seen[h])
            continue;
        seen[h] = 1;
        key[++d] = c[i];
    }
    for (int i = 1; i <= n; ++i)
        p[i] = i;
    sort(p + 1, p + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
        cout << p[i] << (i == n ? '\n' : ' ');
}
