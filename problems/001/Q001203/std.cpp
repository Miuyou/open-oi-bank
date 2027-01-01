#include <bits/stdc++.h>
using namespace std;
struct Card
{
    int id, t;
} a[200005], b[200005];
bool mark[200005];
int pos[200005];

int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].id >> a[i].t;
    while (k--)
    {
        int m, cnt = 0;
        cin >> m;
        while (m--)
        {
            int x, y;
            cin >> x >> y;
            b[x] = a[y];
            if (!mark[x])
            {
                mark[x] = true;
                pos[++cnt] = x;
            }
        }
        for (int i = 1; i <= cnt; ++i)
        {
            int x = pos[i];
            a[x] = b[x];
            mark[x] = false;
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << a[i].id << ' ' << a[i].t << '\n';
}
