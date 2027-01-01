#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct item
{
    int w, h;
    bool operator<(const item &b) const
    {
        return w < b.w;
    }
} a[N], box[N];
multiset<int> heights;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i].w, &a[i].h);
    for (int i = 1; i <= m; ++i)
        scanf("%d%d", &box[i].w, &box[i].h);
    sort(a + 1, a + n + 1);
    sort(box + 1, box + m + 1);
    int p = 1, ans = 0;
    for (int i = 1; i <= m; ++i)
    {
        while (p <= n && a[p].w <= box[i].w)
        {
            heights.insert(a[p].h);
            p++;
        }
        auto it = heights.upper_bound(box[i].h);
        if (it == heights.begin())
            continue;
        --it;
        heights.erase(it);
        ans++;
    }
    cout << ans;
}
