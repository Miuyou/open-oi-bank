#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int x[N], y[N], id[N], r[N], u[N];
bool byrow(int a, int b)
{
    if (y[a] != y[b])
        return y[a] < y[b];
    return x[a] < x[b];
}
bool bycol(int a, int b)
{
    if (x[a] != x[b])
        return x[a] < x[b];
    return y[a] < y[b];
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> y[i];
        id[i] = i;
    }
    sort(id + 1, id + n + 1, byrow);
    for (int i = 1; i < n; ++i)
    {
        int a = id[i], b = id[i + 1];
        if (y[a] == y[b])
            r[a] = b;
    }
    sort(id + 1, id + n + 1, bycol);
    for (int i = 1; i < n; ++i)
    {
        int a = id[i], b = id[i + 1];
        if (x[a] == x[b])
            u[a] = b;
    }
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (!r[i] || !u[i])
            continue;
        if (u[r[i]] && u[r[i]] == r[u[i]])
            ++ans;
    }
    cout << ans;
}
