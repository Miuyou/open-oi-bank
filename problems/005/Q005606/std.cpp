#include <bits/stdc++.h>
using namespace std;
const int N = 410;
int n, d[N][N];
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            cin >> d[i][j];
    int cnt = 0;
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j < i; ++j)
        {
            bool need = 1;
            for (int k = 1; k <= n; ++k)
                if (k != i && k != j)
                {
                    int t = d[i][k] + d[k][j];
                    if (t < d[i][j])
                    {
                        puts("-1");
                        return 0;
                    }
                    if (t == d[i][j])
                        need = 0;
                }
            if (need)
            {
                cnt++;
                sum += d[i][j];
            }
        }
    cout << cnt << " " << sum;
}
