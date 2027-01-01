#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
pair<int, int> h[N], ask[N];
int w[N], num[N];
bool open[N];
long long ans[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> h[i].first;
        h[i].second = i;
    }
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= q; ++i)
    {
        cin >> ask[i].first;
        ask[i].second = i;
    }
    int mn = *min_element(w + 1, w + n + 1);
    sort(h + 1, h + n + 1);
    sort(ask + 1, ask + q + 1);
    long long a = 0, b = 0;
    int j = 1, cnt = 0;
    for (int i = 1; i <= q; ++i)
    {
        auto [d, id] = ask[i];
        while (j <= n && h[j].first <= d)
        {
            int x = h[j++].second;
            int l = x == 1 ? n : x - 1, r = x == n ? 1 : x + 1;
            if (!open[l])
            {
                a += w[x];
                ++cnt;
            }
            if (open[r])
            {
                a -= w[r];
                --cnt;
            }
            if (!open[r])
                b += w[x];
            if (open[l])
                b -= w[l];
            open[x] = true;
        }
        num[id] = j > n ? 1 : cnt;
        ans[id] = j > n ? mn : min(a, b);
    }
    for (int i = 1; i <= q; ++i)
        cout << num[i] << " " << ans[i] << "\n";
}
