#include <bits/stdc++.h>
using namespace std;
int l[3010], r[3010];
int main()
{
    int n, cnt = 0;
    long long sum = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
        {
            int t = min(r[i], r[j]) - max(l[i], l[j]) + 1;
            if (t > 0)
            {
                cnt++;
                sum += t;
            }
        }
    cout << cnt << " " << sum;
}
