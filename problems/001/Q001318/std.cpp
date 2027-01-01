#include <bits/stdc++.h>
using namespace std;
char v[75][105][105];
bool good[105][105];
int h[105], height[105], cnt[105];

int main()
{
    int a, b, c;
    cin >> a >> b >> c;
    for (int i = 1; i <= a; ++i)
    {
        for (int j = 1; j <= b; ++j)
            cin >> (v[i][j] + 1);
    }
    long long ans = 0;
    for (int l = 1; l <= a; ++l)
    {
        for (int j = 1; j <= b; ++j)
            fill(good[j] + 1, good[j] + c + 1, true);
        for (int r = l; r <= a; ++r)
        {
            fill(h + 1, h + c + 1, 0);
            for (int j = 1; j <= b; ++j)
            {
                int top = 0, sum = 0;
                for (int k = 1; k <= c; ++k)
                {
                    good[j][k] = good[j][k] && v[r][j][k] == '1';
                    h[k] = good[j][k] ? h[k] + 1 : 0;
                    int num = 1;
                    while (top && height[top] >= h[k])
                    {
                        sum -= height[top] * cnt[top];
                        num += cnt[top];
                        --top;
                    }
                    height[++top] = h[k];
                    cnt[top] = num;
                    sum += h[k] * num;
                    ans += sum;
                }
            }
        }
    }
    cout << ans;
}
