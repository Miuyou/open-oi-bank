#include <bits/stdc++.h>
using namespace std;
int n, r, p[15];
long long k, u;
vector<long long> a[15], b[15];
void dfs(int i, long long x, int t, vector<long long> v[])
{
    if (i > n)
    {
        v[t].push_back(x);
        return;
    }
    dfs(i + 2, x, t, v);
    if (t == r)
        return;
    while (x <= u / p[i])
    {
        x *= p[i];
        dfs(i + 2, x, t + 1, v);
    }
}
long long calc(long long t)
{
    long long s = 0;
    for (int i = 0; i <= r; ++i)
    {
        int j = b[r - i].size();
        for (long long x : a[i])
        {
            while (j && b[r - i][j - 1] > t / x)
                --j;
            if (!j)
                break;
            s += j;
        }
    }
    return s;
}
int main()
{
    cin >> n >> r >> k >> u;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    dfs(1, 1, 0, a);
    dfs(2, 1, 0, b);
    for (int i = 0; i <= r; ++i)
    {
        sort(a[i].begin(), a[i].end());
        sort(b[i].begin(), b[i].end());
    }
    long long t = calc(u);
    cout << t << " ";
    if (t < k)
    {
        cout << -1;
        return 0;
    }
    long long l = 1, right_bound = u;
    while (l < right_bound)
    {
        long long m = (l + right_bound) / 2;
        if (calc(m) < k)
            l = m + 1;
        else
            right_bound = m;
    }
    cout << l;
}
