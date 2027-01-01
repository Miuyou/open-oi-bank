#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int c[N], k;
struct event
{
    int x, op, l, r;
};
vector<event> e;
vector<int> y;
void add(int x, int v)
{
    for (; x <= k; x += x & -x)
        c[x] += v;
}
int sum(int x)
{
    int res = 0;
    for (; x; x -= x & -x)
        res += c[x];
    return res;
}
long long solve(bool strict)
{
    sort(e.begin(), e.end(), [strict](event a, event b)
         {
        if(a.x!=b.x)return a.x<b.x;
        return strict?a.op<b.op:a.op>b.op; });
    long long ans = 0;
    for (auto [x, op, l, r] : e)
    {
        if (op)
        {
            int p = lower_bound(y.begin(), y.end(), l) - y.begin() + 1;
            add(p, op);
        }
        else
        {
            int a = (strict ? upper_bound(y.begin(), y.end(), l) : lower_bound(y.begin(), y.end(), l)) - y.begin();
            int b = (strict ? lower_bound(y.begin(), y.end(), r) : upper_bound(y.begin(), y.end(), r)) - y.begin();
            ans += sum(b) - sum(a);
        }
    }
    return ans;
}
int main()
{
    int n, m;
    cin >> n >> m;
    while (n--)
    {
        int l, r, b;
        scanf("%d%d%d", &l, &r, &b);
        e.push_back({l, 1, b, b});
        e.push_back({r, -1, b, b});
        y.push_back(b);
    }
    while (m--)
    {
        int x, b, t;
        scanf("%d%d%d", &x, &b, &t);
        e.push_back({x, 0, b, t});
    }
    sort(y.begin(), y.end());
    y.erase(unique(y.begin(), y.end()), y.end());
    k = y.size();
    long long a = solve(0), b = solve(1);
    cout << b << " " << a - b;
}
