#include <bits/stdc++.h>
using namespace std;
const int N = 50000 + 10;
int n, d, c[N], owner[N], id[N], pre[N], que[N];
long long a[N], b[60], mask[60], use[N];
bool pick[N];

bool extend()
{
    fill(b, b + d, 0);
    fill(owner + 1, owner + n + 1, 0);
    fill(pre + 1, pre + n + 1, -1);
    int k = 0, l = 0, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (!pick[i])
            continue;
        owner[c[i]] = i;
        id[i] = k++;
        long long x = a[i], s = 1LL << id[i];
        for (int j = d - 1; j >= 0; --j)
        {
            if (!(x >> j & 1))
                continue;
            if (!b[j])
            {
                b[j] = x;
                mask[j] = s;
                break;
            }
            x ^= b[j];
            s ^= mask[j];
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (pick[i])
            continue;
        long long x = a[i], s = 0;
        for (int j = d - 1; j >= 0; --j)
        {
            if (!(x >> j & 1))
                continue;
            if (!b[j])
                break;
            x ^= b[j];
            s ^= mask[j];
        }
        if (x)
        {
            pre[i] = 0;
            que[r++] = i;
        }
        else
            use[i] = s;
    }
    while (l < r)
    {
        int x = que[l++];
        if (!pick[x])
        {
            int y = owner[c[x]];
            if (!y)
            {
                for (int i = x; i; i = pre[i])
                    pick[i] = !pick[i];
                return true;
            }
            if (pre[y] < 0)
            {
                pre[y] = x;
                que[r++] = y;
            }
        }
        else
        {
            for (int i = 1; i <= n; ++i)
            {
                if (pick[i] || pre[i] >= 0)
                    continue;
                if (use[i] >> id[x] & 1)
                {
                    pre[i] = x;
                    que[r++] = i;
                }
            }
        }
    }
    return false;
}

int main()
{
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
        cin >> c[i] >> a[i];
    int ans = 0;
    while (ans < d && extend())
        ans++;
    cout << ans;
}
