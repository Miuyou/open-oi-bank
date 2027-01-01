#include <bits/stdc++.h>
using namespace std;
int n, p[20];
long long k, m;
vector<long long> a, b;
void dfs(int i, long long x, vector<long long> &v)
{
    if (i > n)
    {
        v.push_back(x);
        return;
    }
    while (1)
    {
        dfs(i + 2, x, v);
        if (x > m / p[i])
            break;
        x *= p[i];
    }
}
bool check(long long x)
{
    int j = b.size();
    long long cnt = 0;
    for (long long t : a)
    {
        while (j && b[j - 1] > x / t)
            --j;
        if (!j)
            break;
        cnt += j;
        if (cnt >= k)
            return true;
    }
    return false;
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    sort(p + 1, p + n + 1);
    dfs(1, 1, a);
    dfs(2, 1, b);
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    if (!check(m))
    {
        cout << -1;
        return 0;
    }
    long long l = 1, r = m;
    while (l < r)
    {
        long long mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    cout << l;
}
