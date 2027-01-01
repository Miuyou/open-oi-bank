#include <bits/stdc++.h>
using namespace std;
int a[25], n, w;
bool bad[1 << 20];
bool dfs(int s, int v)
{
    if (s == (1 << n) - 1)
        return true;
    if (bad[s])
        return false;
    bad[s] = true;
    int last = -1;
    for (int i = 0; i < n; ++i)
    {
        if ((s >> i & 1) || a[i] == last)
            continue;
        if (v + a[i] > w)
            continue;
        if (dfs(s | (1 << i), (v + a[i]) % w))
            return true;
        if (!v)
            return false;
        last = a[i];
    }
    return false;
}
int main()
{
    int k;
    cin >> n >> k;
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        w += a[i];
    }
    sort(a, a + n, greater<int>());
    if (w % k || a[0] > w / k)
    {
        cout << "NO";
        return 0;
    }
    w /= k;
    cout << (dfs(0, 0) ? "YES" : "NO");
}
