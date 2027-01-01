#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
set<int> a[N];
int cnt[N], len[N];
void add(int x, int d)
{
    if (!a[x].insert(d).second)
        return;
    ++cnt[x];
    if (a[x].count(d - 1))
        --cnt[x];
    if (a[x].count(d + 1))
        --cnt[x];
}
int main()
{
    int n, q;
    cin >> n >> q;
    while (q--)
    {
        int t, x, y;
        cin >> t >> x >> y;
        if (t == 1)
        {
            add(x, y);
            ++len[x];
        }
        else
        {
            if (len[x] < len[y])
            {
                a[x].swap(a[y]);
                swap(cnt[x], cnt[y]);
                swap(len[x], len[y]);
            }
            for (int d : a[y])
                add(x, d);
            len[x] += len[y];
            a[y].clear();
            len[y] = cnt[y] = 0;
        }
        cout << a[x].size() << " " << cnt[x] << "\n";
    }
}
