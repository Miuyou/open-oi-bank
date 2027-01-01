#include <bits/stdc++.h>
using namespace std;
const int N = 6010;
int f[N];
int main()
{
    string a, b;
    cin >> a >> b;
    int m = b.size(), ans = 0, cnt = 0;
    for (char x : a)
    {
        for (int j = m; j >= 1; --j)
        {
            if (x == b[j - 1])
                f[j] = f[j - 1] + 1;
            else
                f[j] = 0;
            if (f[j] > ans)
            {
                ans = f[j];
                cnt = 1;
            }
            else if (f[j] && f[j] == ans)
                cnt++;
        }
    }
    cout << ans << " " << cnt;
}
