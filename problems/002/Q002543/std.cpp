#include <bits/stdc++.h>
using namespace std;
int n, a[15];
int gap()
{
    int s = 0;
    for (int i = 1; i <= n; ++i)
        s += abs(a[i] - a[i + 1]) != 1;
    return s;
}
bool dfs(int left, int last)
{
    int h = gap();
    if (!h)
        return true;
    if (h > left)
        return false;
    for (int k = 2; k <= n; ++k)
    {
        if (k == last)
            continue;
        reverse(a + 1, a + k + 1);
        if (dfs(left - 1, k))
            return true;
        reverse(a + 1, a + k + 1);
    }
    return false;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    a[n + 1] = n + 1;
    int d = 0;
    while (!dfs(d, 0))
        d++;
    cout << d;
}
