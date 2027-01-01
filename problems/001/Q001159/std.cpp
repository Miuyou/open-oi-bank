#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m, g;
    cin >> n >> m >> g;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            if (i == n && j == g)
                cout << 'E';
            else if (i == 1 || i == n || j == 1 || j == m)
                cout << '#';
            else
                cout << '.';
        }
        cout << '\n';
    }
}
