#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
string a[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i + 1 < n; ++i)
    {
        for (int j = 0; j + 1 < m; ++j)
        {
            if (a[i][j] == '1')
            {
                a[i][j] ^= 1;
                a[i + 1][j] ^= 1;
                a[i][j + 1] ^= 1;
                a[i + 1][j + 1] ^= 1;
            }
        }
    }
    for (int i = 0; i < n; ++i)
        cout << a[i] << "\n";
}
