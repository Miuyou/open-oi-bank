#include <bits/stdc++.h>
using namespace std;
int v[40][40][125];
long long layer[40][125], col[125];

int main()
{
    int a, b, c;
    cin >> a >> b >> c;
    for (int i = 1; i <= a; ++i)
    {
        for (int j = 1; j <= b; ++j)
        {
            for (int k = 1; k <= c; ++k)
                cin >> v[i][j][k];
        }
    }
    long long best = LLONG_MIN, ways = 0;
    for (int l = 1; l <= a; ++l)
    {
        memset(layer, 0, sizeof layer);
        for (int r = l; r <= a; ++r)
        {
            for (int j = 1; j <= b; ++j)
            {
                for (int k = 1; k <= c; ++k)
                    layer[j][k] += v[r][j][k];
            }
            for (int u = 1; u <= b; ++u)
            {
                fill(col + 1, col + c + 1, 0);
                for (int d = u; d <= b; ++d)
                {
                    long long sum = 0, low = 0, cnt = 1;
                    for (int k = 1; k <= c; ++k)
                    {
                        col[k] += layer[d][k];
                        sum += col[k];
                        long long score = sum - low;
                        if (score > best)
                        {
                            best = score;
                            ways = cnt;
                        }
                        else if (score == best)
                            ways += cnt;
                        if (sum < low)
                        {
                            low = sum;
                            cnt = 1;
                        }
                        else if (sum == low)
                            ++cnt;
                    }
                }
            }
        }
    }
    cout << best << ' ' << ways;
}
