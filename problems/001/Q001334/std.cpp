#include <bits/stdc++.h>
using namespace std;
struct Tag
{
    int price;
} tag[200005];
struct Item
{
    Tag *tag;
} item[200005];

int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int j = 1; j <= m; ++j)
        cin >> tag[j].price;
    for (int i = 1; i <= n; ++i)
    {
        int j;
        cin >> j;
        item[i].tag = &tag[j];
    }
    long long ans = 0;
    while (q--)
    {
        char c;
        int x, y;
        cin >> c >> x >> y;
        if (c == 'P')
            tag[x].price = y;
        if (c == 'T')
            item[x].tag = &tag[y];
        if (c == 'S')
            ans += 1LL * item[x].tag->price * y;
    }
    cout << ans;
}
