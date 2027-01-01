#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
struct node
{
    long long a, b;
    int id;
} p[N];
bool cmp(const node &x, const node &y)
{
    long long u = (x.a - 1) * y.b, v = (y.a - 1) * x.b;
    if (u != v)
        return u < v;
    return x.id < y.id;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i].a >> p[i].b;
        p[i].id = i;
    }
    sort(p + 1, p + n + 1, cmp);
    long long x = 0;
    for (int i = 1; i <= n; ++i)
        x = (p[i].a * x + p[i].b) % mod;
    cout << x << "\n";
    for (int i = 1; i <= n; ++i)
        cout << p[i].id << (i == n ? '\n' : ' ');
}
