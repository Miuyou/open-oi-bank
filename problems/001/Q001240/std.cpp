#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    char c;
    string s;
    cin >> n >> m >> c;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s;
        for (int j = 0; j < m; ++j)
        {
            int y = i % 2 ? j : m - 1 - j;
            if (s[y] == c)
            {
                cout << i << " " << y + 1;
                return 0;
            }
        }
    }
    cout << "0 0";
}
