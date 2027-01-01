#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int x[N], k[N], last[N];
long long len[N], old[N];

int main()
{
    int m, q;
    cin >> m >> q;
    for (int i = 1; i <= q; ++i)
    {
        char c;
        cin >> c >> x[i] >> k[i];
        int j = x[i];
        old[i] = len[j];
        if (c == 'W')
        {
            last[j] = i;
            len[j] = 0;
        }
        len[j] += k[i];
    }
    long long total = 0, best = -1;
    for (int j = 1; j <= m; ++j)
        total += len[j];
    int id = 0;
    for (int i = 1; i <= q; ++i)
    {
        long long now = total;
        int a = x[i], b = x[i - 1];
        if (last[a] == i)
            now += old[i];
        if (last[a] <= i)
            now -= k[i];
        if (b && last[b] <= i)
            now += k[i];
        if (now > best)
        {
            best = now;
            id = i;
        }
    }
    cout << best << ' ' << id;
}
