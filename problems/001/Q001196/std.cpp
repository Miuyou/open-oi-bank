#include <bits/stdc++.h>
using namespace std;
struct Score
{
    int a, b;
} val[200005];
int id[200005];

int main()
{
    int n, q, cnt = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> id[i];
        cin >> val[id[i]].a >> val[id[i]].b;
    }
    while (q--)
    {
        int i, a, b, x, y;
        cin >> i >> a >> b >> x >> y;
        if (val[i].a == a && val[i].b == b)
        {
            val[i] = {x, y};
            ++cnt;
        }
    }
    cout << cnt << '\n';
    for (int i = 1; i <= n; ++i)
    {
        cout << id[i] << ' ' << val[id[i]].a << ' ' << val[id[i]].b << '\n';
    }
}
