#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int n, c[N];
bool bad[N];
int main()
{
    int m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        c[x]++;
        m = max(m, x);
    }
    int cnt = 0;
    long long sum = 0;
    for (int i = 1; i <= m; ++i)
        if (c[i])
        {
            if (!bad[i] && c[i] == 1)
            {
                cnt++;
                sum += i;
            }
            for (int j = i + i; j <= m; j += i)
                bad[j] = 1;
        }
    cout << cnt << " " << sum;
}
