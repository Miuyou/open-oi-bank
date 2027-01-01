#include <bits/stdc++.h>
using namespace std;
int b[200005];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int i = 1; i <= m; ++i)
    {
        int x;
        cin >> x;
        if (b[x] == 0)
        {
            cout << i << ' ' << x;
            return 0;
        }
        if (b[x] > 0)
            --b[x];
    }
    cout << "0 0";
}
