#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int cnt[N], p[N], top;
int main()
{
    int q;
    cin >> q;
    long long sum = 0;
    while (q--)
    {
        int op, k;
        cin >> op >> k;
        if (op == 1)
        {
            cnt[++top] = k;
            cin >> p[top];
            sum += k;
        }
        else if (sum < k)
            cout << -1 << "\n";
        else
        {
            long long ans = 0;
            sum -= k;
            while (k)
            {
                int x = min(k, cnt[top]);
                ans += 1LL * x * p[top];
                k -= x;
                cnt[top] -= x;
                if (!cnt[top])
                    --top;
            }
            cout << ans << "\n";
        }
    }
}
