#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    int k;
    cin >> n >> k;
    for (int x = 1; x <= 2; ++x)
    {
        int sum = k / 2 * 3 + k % 2 * x;
        if (sum > n || (n - sum) % 2)
            continue;
        for (int i = 1; i <= k; ++i)
        {
            int t = i % 2 ? x : 3 - x;
            if (i < k)
                cout << t << " ";
            else
                cout << n - sum + t;
        }
        return 0;
    }
    cout << -1;
}
