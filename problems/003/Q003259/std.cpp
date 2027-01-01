#include <bits/stdc++.h>
using namespace std;
const int N = 1005;
bitset<N> a[N];
int pos[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        int b;
        cin >> s >> b;
        for (int j = 1; j <= m; ++j)
            a[i][j] = s[j - 1] - '0';
        a[i][0] = b;
    }
    int r = 0;
    for (int j = m; j >= 1; --j)
    {
        int p = r + 1;
        while (p <= n && !a[p][j])
            ++p;
        if (p > n)
            continue;
        swap(a[++r], a[p]);
        pos[r] = j;
        for (int i = 1; i <= n; ++i)
            if (i != r && a[i][j])
                a[i] ^= a[r];
    }
    for (int i = r + 1; i <= n; ++i)
    {
        if (a[i][0])
        {
            cout << -1;
            return 0;
        }
    }
    string s(m, '0');
    for (int i = 1; i <= r; ++i)
        s[pos[i] - 1] = '0' + a[i][0];
    cout << s;
}
