#include <bits/stdc++.h>
using namespace std;
int n, a[25], lim;
bool dfs(int k)
{
    if (a[k] == n)
        return true;
    if (k == lim || (a[k] << (lim - k)) < n)
        return false;
    bool vis[160] = {};
    for (int i = k; i >= 0; --i)
        for (int j = i; j >= 0; --j)
        {
            int x = a[i] + a[j];
            if (x <= a[k])
                break;
            if (x > n || vis[x])
                continue;
            vis[x] = true;
            a[k + 1] = x;
            if (dfs(k + 1))
                return true;
        }
    return false;
}
int main()
{
    cin >> n;
    a[0] = 1;
    while (!dfs(0))
        lim++;
    cout << lim;
}
