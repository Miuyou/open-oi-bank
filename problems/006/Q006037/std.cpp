#include <bits/stdc++.h>
using namespace std;
long long m;
struct node
{
    long long a, b, c, d;
} f[10];
node mul(node x, node y)
{
    return {(x.a * y.a + x.b * y.c) % m, (x.a * y.b + x.b * y.d) % m, (x.c * y.a + x.d * y.c) % m,
            (x.c * y.b + x.d * y.d) % m};
}
int main()
{
    string s;
    cin >> s >> m;
    f[0] = {1, 0, 0, 1};
    f[1] = {1, 1, 1, 0};
    for (int i = 2; i <= 9; ++i)
        f[i] = mul(f[i - 1], f[1]);
    node z = f[0];
    for (char c : s)
    {
        node x = mul(z, z), y = mul(x, x);
        z = mul(mul(mul(y, y), x), f[c - '0']);
    }
    cout << z.a;
}
