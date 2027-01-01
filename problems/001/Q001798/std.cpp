#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, a[N], b[N], p[N];
pair<int, int> wrong(int skip)
{
    int j = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = p[i];
        if (x == skip)
            continue;
        if (j)
        {
            if (a[j] == a[x] && b[j] != b[x])
                return {j, x};
            if (a[j] < a[x] && b[j] >= b[x])
                return {j, x};
        }
        j = x;
    }
    return {0, 0};
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        p[i] = i;
    }
    for (int i = 1; i <= n; ++i)
        scanf("%d", &b[i]);
    sort(p + 1, p + n + 1, [](int x, int y)
         { return a[x] < a[y]; });
    auto [x, y] = wrong(0);
    if (!x)
    {
        cout << n << " 1";
        return 0;
    }
    int ans = 0, pos = n + 1;
    for (int t : {x, y})
        if (!wrong(t).first)
        {
            ans++;
            pos = min(pos, t);
        }
    cout << ans << " " << (ans ? pos : 0);
}
