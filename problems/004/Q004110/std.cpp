#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
char s[N];
bool ok[N];
int main()
{
    int n, m;
    cin >> n >> m >> (s + 1);
    int a = 0, b = 0, c = 0;
    for (int i = 1; i <= n; ++i)
        ok[i] = s[i] == '1';
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (s[x] == '1' && s[y] == '1')
            ++a;
        if (s[x] == '0' && s[y] == '0')
            ++b;
        if (s[x] == '1')
            ok[y] = true;
        if (s[y] == '1')
            ok[x] = true;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!ok[i])
            ++c;
    }
    cout << a << " " << b << " " << c;
}
