#include <bits/stdc++.h>
using namespace std;
const int N = 2000010;
int c[N], a[200010];
long long s[N];
int main()
{
    int q, m = 1;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    for (int i = 2; i <= m; ++i)
        if (!c[i])
            for (int j = i; j <= m; j += i)
            {
                ++c[j];
                s[j] += i;
            }
    for (int i = 1; i <= m; ++i)
    {
        c[i] += c[i - 1];
        s[i] += s[i - 1];
    }
    for (int i = 1; i <= q; ++i)
        cout << c[a[i]] << " " << s[a[i]] << "\n";
}
