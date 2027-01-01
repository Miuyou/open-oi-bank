#include <bits/stdc++.h>
using namespace std;
struct Box
{
    int id, w;
} a[200005];
int price[200005], pos[200005];

int main()
{
    int n, q;
    cin >> n >> q;
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> price[i] >> a[i].id >> a[i].w;
        pos[a[i].id] = i;
        sum += 1LL * price[i] * a[i].w;
    }
    while (q--)
    {
        char op;
        int x, y;
        cin >> op >> x >> y;
        if (op == 'B')
        {
            x = pos[x];
            y = pos[y];
        }
        sum += 1LL * (price[x] - price[y]) * (a[y].w - a[x].w);
        swap(a[x], a[y]);
        pos[a[x].id] = x;
        pos[a[y].id] = y;
        cout << sum << '\n';
    }
}
