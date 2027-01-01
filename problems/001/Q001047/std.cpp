#include <bits/stdc++.h>
using namespace std;
int last[200005], id[200005], score[200005];
int main()
{
    int n, m, d;
    cin >> n >> m >> d;
    for (int i = 1; i <= n; ++i)
        last[i] = -1;
    while (m--)
    {
        int x, t, s, v;
        cin >> x >> t >> s >> v;
        if (t > d)
            continue;
        if (t > last[x] || (t == last[x] && s > id[x]))
        {
            last[x] = t;
            id[x] = s;
            score[x] = max(v, 0);
        }
    }
    int cnt = 0, sum = 0;
    for (int i = 1; i <= n; ++i)
        if (last[i] != -1)
        {
            ++cnt;
            sum += score[i];
        }
    cout << cnt << ' ' << sum;
}
