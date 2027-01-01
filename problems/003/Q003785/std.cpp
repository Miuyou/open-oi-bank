#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, sa[N], rk[N], tmp[N], id[N], cnt[N], h[N];
string s;
void build()
{
    n = s.size();
    s = " " + s;
    int m = 127;
    for (int i = 1; i <= n; ++i)
        cnt[rk[i] = s[i]]++;
    for (int i = 1; i <= m; ++i)
        cnt[i] += cnt[i - 1];
    for (int i = n; i; --i)
        sa[cnt[rk[i]]--] = i;
    for (int k = 1; k <= n; k *= 2)
    {
        int p = 0;
        for (int i = n - k + 1; i <= n; ++i)
            id[++p] = i;
        for (int i = 1; i <= n; ++i)
            if (sa[i] > k)
                id[++p] = sa[i] - k;
        fill(cnt, cnt + m + 1, 0);
        for (int i = 1; i <= n; ++i)
            cnt[rk[i]]++;
        for (int i = 1; i <= m; ++i)
            cnt[i] += cnt[i - 1];
        for (int i = n; i; --i)
            sa[cnt[rk[id[i]]]--] = id[i];
        p = 0;
        for (int i = 1; i <= n; ++i)
        {
            int x = sa[i], y = sa[i - 1];
            if (i == 1 || rk[x] != rk[y] || (x + k <= n ? rk[x + k] : 0) != (y + k <= n ? rk[y + k] : 0))
                p++;
            tmp[x] = p;
        }
        copy(tmp + 1, tmp + n + 1, rk + 1);
        m = p;
        if (m == n)
            break;
    }
    for (int i = 1, k = 0; i <= n; ++i)
    {
        if (k)
            k--;
        if (rk[i] == 1)
            continue;
        int j = sa[rk[i] - 1];
        while (i + k <= n && j + k <= n && s[i + k] == s[j + k])
            k++;
        h[rk[i]] = k;
    }
}
deque<int> a, b;
int main()
{
    int k;
    cin >> s >> k;
    build();
    if (k == 1)
    {
        cout << n << " " << 1;
        return 0;
    }
    int ans = 0, pos = 0;
    for (int i = 1; i <= n; ++i)
    {
        while (!a.empty() && h[a.back()] >= h[i])
            a.pop_back();
        while (!b.empty() && sa[b.back()] >= sa[i])
            b.pop_back();
        a.push_back(i);
        b.push_back(i);
        while (a.front() <= i - k + 1)
            a.pop_front();
        while (b.front() <= i - k)
            b.pop_front();
        if (i < k)
            continue;
        int len = h[a.front()], p = sa[b.front()];
        if (len > ans || (len == ans && p < pos))
        {
            ans = len;
            pos = p;
        }
    }
    cout << ans << " " << pos;
}
