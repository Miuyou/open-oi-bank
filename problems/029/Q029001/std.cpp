#include <bits/stdc++.h>
using namespace std;
int best[105], pos[105];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int sum = 0;
        for (int j = 1; j <= m; ++j)
        {
            int x;
            cin >> x;
            sum += x;
            if (i == 1 || x > best[j])
            {
                best[j] = x;
                pos[j] = i;
            }
        }
        cout << sum << (i == n ? '\n' : ' ');
    }
    for (int j = 1; j <= m; ++j)
        cout << pos[j] << (j == m ? '\n' : ' ');
}
