#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Plan
{
    ll cost;
    int r, c;
};
bool cmp(Plan x, Plan y)
{
    if (x.cost != y.cost)
        return x.cost < y.cost;
    return x.r < y.r;
}
int main()
{
    int n, q;
    ll a, b;
    cin >> n >> a >> b >> q;
    vector<Plan> p;
    for (int i = 1; i <= n / i; ++i)
    {
        if (n % i)
            continue;
        int j = n / i;
        p.push_back({(i - 1) * a + (j - 1) * b, i, j});
        if (i != j)
            p.push_back({(j - 1) * a + (i - 1) * b, j, i});
    }
    sort(p.begin(), p.end(), cmp);
    while (q--)
    {
        int k;
        cin >> k;
        if (k > (int)p.size())
        {
            cout << -1 << "\n";
            continue;
        }
        Plan z = p[k - 1];
        cout << z.cost << " " << z.r << " " << z.c << "\n";
    }
}
