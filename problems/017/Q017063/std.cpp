#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int v[N][3];
long long f[N][3];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        for (int x = 0; x < 3; ++x)
            cin >> v[i][x];
        for (int x = 0; x < 3; ++x)
        {
            int c = v[i][(x + 2) % 3];
            f[i][x] = i == 1 ? c : -1;
            for (int y = 0; y < 3 && i > 1; ++y)
            {
                if (v[i - 1][(y + 1) % 3] != v[i][x] || f[i - 1][y] < 0)
                    continue;
                f[i][x] = max(f[i][x], f[i - 1][y] + c);
            }
        }
    }
    cout << *max_element(f[n], f[n] + 3);
}
