#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int del[N];
int main()
{
    int n, k, sum = 0;
    long long ans = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        sum -= del[i];
        if (sum > x || (sum < x && i + k - 1 > n))
        {
            cout << -1;
            return 0;
        }
        if (x > sum)
        {
            del[i + k] = x - sum;
            ans += x - sum;
            sum = x;
        }
    }
    cout << ans;
}
