#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
vector<int> e[N], a[N];
int down[N], up[N], cnt[N], tag[N], ans[N];
void add(int u, int v)
{
    if (up[u])
        cnt[up[u]] += v;
    for (int y : e[u])
        if (down[y])
            cnt[down[y]] += v;
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int p, m;
        cin >> p >> m;
        if (p)
            e[p].push_back(i);
        while (m--)
        {
            int x;
            cin >> x;
            a[i].push_back(x);
        }
    }
    for (int i = n; i >= 1; --i)
    {
        add(i, 1);
        int num = 0, last = 0;
        for (int x : a[i])
        {
            if (cnt[x])
                continue;
            ++num;
            last = x;
        }
        add(i, -1);
        if (!num)
        {
            for (int j = 1; j <= n; ++j)
                cout << 0 << " ";
            return 0;
        }
        if (num == 1)
            down[i] = last;
    }
    for (int i = 1; i <= n; ++i)
    {
        add(i, 1);
        int last = 0;
        for (int x : a[i])
        {
            tag[x] = i;
            if (!cnt[x])
                ++ans[i], last = x;
        }
        for (int y : e[i])
        {
            int x = down[y];
            bool more = x && tag[x] == i && cnt[x] == 1;
            if (ans[i] == 1 && !more)
                up[y] = last;
        }
        add(i, -1);
        cout << ans[i] << " ";
    }
}
