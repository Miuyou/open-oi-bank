#include <bits/stdc++.h>
using namespace std;
int a[1000010], f[1000010];
int main()
{
    string s;
    cin >> s;
    int n = s.size();
    for (int i = 1; i <= n; ++i)
        a[i] = a[i - 1] + (s[i - 1] == '(' ? 1 : -1);
    f[n] = a[n];
    for (int i = n - 1; i; --i)
        f[i] = min(f[i + 1], a[i]);
    int c = 0, p = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i - 1] < 0)
            break;
        int x = s[i - 1] == '(' ? -2 : 2;
        if (a[n] + x == 0 && f[i] + x >= 0)
        {
            ++c;
            if (!p)
                p = i;
        }
    }
    cout << c << " " << p;
}
