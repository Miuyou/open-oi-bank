#include <bits/stdc++.h>
using namespace std;
long long m;
struct node
{
    long long n, p, s, t;
};
node join(node x, node y)
{
    long long w = (y.t + x.n * y.s) % m;
    return {(x.n + y.n) % m, x.p * y.p % m, (x.s + x.p * y.s) % m, (x.t + x.p * w) % m};
}
int main()
{
    long long n, a;
    cin >> n >> a >> m;
    node f = {1, a % m, 1, 1}, g = {0, 1, 0, 0};
    while (n)
    {
        if (n & 1)
            g = join(g, f);
        f = join(f, f);
        n >>= 1;
    }
    cout << g.t;
}
