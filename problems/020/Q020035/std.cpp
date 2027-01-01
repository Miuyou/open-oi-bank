#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
struct Bill
{
    int s;
    ll a, b, c;
};
struct Site
{
    ll a, b, c, price;
    ll trucks() const
    {
        return c + (max(0LL, a - c) + 2 * b + 3) / 4;
    }
};
Bill bill[N];
Site site[N];
ll cnt, cost;
void update(Bill x, int sign)
{
    Site &y = site[x.s];
    ll old = y.trucks();
    y.a += sign * x.a;
    y.b += sign * x.b;
    y.c += sign * x.c;
    ll d = y.trucks() - old;
    cnt += d;
    cost += d * y.price;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> site[i].price;
    while (q--)
    {
        int k;
        cin >> k;
        Bill &x = bill[k];
        if (x.s)
            update(x, -1);
        cin >> x.s >> x.a >> x.b >> x.c;
        update(x, 1);
        cout << cnt << " " << cost << "\n";
    }
}
