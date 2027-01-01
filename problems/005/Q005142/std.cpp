#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int n, a[N], u[N], v[N], l = 1, r, p = 1, t, x = 1;
void add(int i, int k)
{
    while (l <= r && a[u[r]] <= a[i])
        --r;
    while (p <= t && a[v[t]] >= a[i])
        --t;
    u[++r] = v[++t] = i;
    while (a[u[l]] - a[v[p]] > k)
    {
        if (u[l] == x)
            ++l;
        if (v[p] == x)
            ++p;
        ++x;
    }
}

int main()
{
    int k;
    cin >> n >> k;
    long long cnt = 0, sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        add(i, k);
        long long z = i - x + 1;
        cnt += z;
        sum += z * (z + 1) / 2;
    }
    cout << cnt << ' ' << sum;
}
