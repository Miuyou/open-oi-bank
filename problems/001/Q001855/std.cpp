#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, d[N], pos = 1;
char c[N];
string ans;
char build(int dep)
{
    if (pos > n || d[pos] < dep)
        return 0;
    char x;
    if (d[pos] == dep)
        x = c[pos++];
    else
    {
        char a = build(dep + 1);
        if (!a)
            return 0;
        char b = build(dep + 1);
        if (!b)
            return 0;
        if (a == b)
            x = a;
        else
            x = 'R' + 'G' + 'B' - a - b;
    }
    ans += x;
    return x;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d %c", &d[i], &c[i]);
    if (build(0) && pos > n)
        cout << ans;
    else
        cout << "NO";
}
