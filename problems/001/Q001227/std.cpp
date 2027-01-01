#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int last[N], nxt[N], sizeNow[N], delta[N], q;
long long tr[N * 2], pre[N], suf[N];

long long query(int l, int r)
{
    long long ans = 0;
    for (l += q - 1, r += q; l < r; l /= 2, r /= 2)
    {
        if (l & 1)
            ans = max(ans, tr[l++]);
        if (r & 1)
            ans = max(ans, tr[--r]);
    }
    return ans;
}
int main()
{
    int n;
    cin >> n >> q;
    long long sum = 0;
    for (int i = 1; i <= q; ++i)
    {
        int x, s;
        cin >> x >> s;
        if (last[x])
            nxt[last[x]] = i;
        last[x] = i;
        nxt[i] = q;
        delta[i] = sizeNow[x] - s;
        tr[q + i - 1] = sum + s;
        pre[i] = max(pre[i - 1], sum + s);
        sum -= delta[i];
        sizeNow[x] = s;
    }
    for (int i = q - 1; i >= 1; --i)
        tr[i] = max(tr[i * 2], tr[i * 2 + 1]);
    for (int i = q; i >= 1; --i)
        suf[i] = max(suf[i + 1], tr[q + i - 1]);
    long long best = LLONG_MAX;
    int id = 0, cnt = 0;
    for (int i = 1; i <= q; ++i)
    {
        int r = nxt[i];
        long long v = max(pre[i - 1], suf[r + 1]);
        if (i < r)
            v = max(v, query(i + 1, r) + delta[i]);
        if (v < best)
        {
            best = v;
            id = i;
            cnt = 1;
        }
        else if (v == best)
            ++cnt;
    }
    cout << best << ' ' << id << ' ' << cnt;
}
