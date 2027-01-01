#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int b, m, q;
long long h[N], pw[N];
string s;
int get(int x, int k)
{
    return (h[x + k] - h[x] * pw[k] % m + m) % m;
}
int main()
{
    cin >> b >> m >> q >> s;
    pw[0] = 1;
    for (int i = 0; i < (int)s.size(); ++i)
    {
        pw[i + 1] = pw[i] * b % m;
        h[i + 1] = (h[i] * b + s[i] - 'a' + 1) % m;
    }
    while (q--)
    {
        int x, y, k;
        scanf("%d%d%d", &x, &y, &k);
        x--;
        y--;
        if (get(x, k) != get(y, k))
            puts("0");
        else if (s.compare(x, k, s, y, k))
            puts("1");
        else
            puts("2");
    }
}
