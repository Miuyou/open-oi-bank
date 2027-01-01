#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, fa[N], sz[N];
int get(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = get(fa[x]);
}
int cnt[N];
bool join(int x, int y)
{
    x = get(x);
    y = get(y);
    if (x == y)
        return false;
    if (sz[x] < sz[y])
        swap(x, y);
    cnt[x] += cnt[y];
    fa[y] = x;
    sz[x] += sz[y];
    return true;
}
void init(int lim)
{
    for (int i = 1; i <= lim; ++i)
        fa[i] = i, sz[i] = 1;
}

int main()
{
    int m;
    cin >> n >> m;
    init(n);
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        join(x, y);
        ++cnt[get(x)];
    }
    int ans = 1;
    for (int i = 1; i <= n; ++i)
        if (fa[i] == i)
        {
            if (sz[i] != cnt[i])
            {
                cout << 0;
                return 0;
            }
            ans = ans * 2 % 998244353;
        }
    cout << ans;
}
