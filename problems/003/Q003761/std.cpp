#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int tr[N][2], a[N];
int main()
{
    int m, x;
    cin >> m >> x;
    for (int i = 1; i <= m; ++i)
        cin >> tr[i][0] >> tr[i][1] >> a[i];
    string s;
    cin >> s;
    int pos = a[x] ? 0 : -1, cnt = a[x];
    for (int i = 0; i < (int)s.size(); ++i)
    {
        x = tr[x][s[i] - '0'];
        cnt += a[x];
        if (a[x] && pos == -1)
            pos = i + 1;
    }
    cout << pos << " " << cnt << " " << x;
}
