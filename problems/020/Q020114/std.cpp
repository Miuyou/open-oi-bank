#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int p[N], a[N], d[N];
long long cnt[N], base[N], h[N], pre[N], suf[N];
vector<int> son[N];
int main()
{
    int n;
    long long b;
    cin >> n >> b;
    for (int i = 1; i <= n; ++i)
    {
        int r;
        cin >> p[i] >> r >> a[i];
        if (i == 1)
            cnt[i] = 1;
        else
        {
            son[p[i]].push_back(i);
            cnt[i] = cnt[p[i]] > b / r ? b + 1 : cnt[p[i]] * r;
        }
    }
    vector<int> st = {1}, order;
    while (!st.empty())
    {
        int i = st.back();
        st.pop_back();
        order.push_back(i);
        long long s = base[i];
        for (int j : son[i])
        {
            base[j] = s;
            st.push_back(j);
            s += a[j];
        }
        h[i] = s + a[i];
    }
    reverse(order.begin(), order.end());
    for (int i = 1; i <= n; ++i)
    {
        int x = order[i - 1];
        d[x] = i;
        pre[i] = max(pre[i - 1], h[x]);
    }
    for (int i = n; i >= 1; --i)
        suf[i] = max(suf[i + 1], h[order[i - 1]]);
    long long ans = pre[n], cost = 0;
    int id = 0;
    for (int i = 2; i <= n; ++i)
    {
        if (cnt[p[i]] > b / a[i])
            continue;
        long long w = cnt[p[i]] * a[i];
        long long v = max({pre[d[i]], suf[d[p[i]] + 1], pre[n] - a[i]});
        if (v < ans || (v == ans && w < cost))
        {
            ans = v;
            cost = w;
            id = i;
        }
    }
    cout << ans << " " << cost << " " << id << "\n";
}
