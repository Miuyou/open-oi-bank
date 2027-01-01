#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    cin >> n;
    int best = 20, cnt = 0;
    for (long long i = 1; i * i <= n; ++i)
        if (n % i == 0)
        {
            int t = to_string(n / i).size();
            if (t < best)
            {
                best = t;
                cnt = 0;
            }
            if (t == best)
                cnt++;
        }
    cout << best << " " << cnt;
}
