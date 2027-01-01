#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct Info
{
    int h, d;
};
Info join(Info a, Info b)
{
    return {max(a.h, b.h), max({a.d, b.d, a.h + b.h})};
}
Info lift(Info a)
{
    return {a.h + 1, max(a.d, a.h + 1)};
}
int p[N];
vector<int> son[N];
Info sub[N], out[N], pre[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        if (p[i])
            son[p[i]].push_back(i);
    }
    for (int i = n; i >= 2; --i)
        sub[p[i]] = join(sub[p[i]], lift(sub[i]));
    for (int i = 1; i <= n; ++i)
    {
        pre[0] = i == 1 ? Info{0, 0} : lift(out[i]);
        int k = son[i].size();
        for (int j = 0; j < k; ++j)
            pre[j + 1] = join(pre[j], lift(sub[son[i][j]]));
        Info suf = {0, 0};
        for (int j = k - 1; j >= 0; --j)
        {
            int y = son[i][j];
            out[y] = join(pre[j], suf);
            suf = join(suf, lift(sub[y]));
        }
    }
    int best = n, cnt = 0;
    for (int i = 2; i <= n; ++i)
    {
        int v = (sub[i].d + 1) / 2 + (out[i].d + 1) / 2;
        if (v < best)
        {
            best = v;
            cnt = 1;
        }
        else if (v == best)
            ++cnt;
    }
    cout << best << " " << cnt;
}
