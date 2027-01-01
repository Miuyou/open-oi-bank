#include <bits/stdc++.h>
using namespace std;
int main()
{
    int k;
    while (cin >> k && k != -1)
    {
        long long sum = 0;
        int cnt = 0;
        for (int i = 1; i <= k; ++i)
        {
            int x;
            cin >> x;
            if (sum + x >= 0)
                sum += x;
            else
                ++cnt;
        }
        cout << cnt << ' ' << sum << '\n';
    }
}
