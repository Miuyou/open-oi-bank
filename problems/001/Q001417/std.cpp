#include <bits/stdc++.h>
using namespace std;
int main()
{
    int v, cnt = 0, x = 1, y = 1, z = 1;
    cin >> v;
    long long ans = 1LL << 62;
    for (int a = 1; 1LL * a * a * a <= v; ++a)
    {
        if (v % a)
            continue;
        int t = v / a;
        for (int b = a; b * b <= t; ++b)
        {
            if (t % b)
                continue;
            int c = t / b;
            cnt++;
            long long s = 1LL * a * b + 1LL * a * c + 1LL * b * c;
            if (s < ans)
            {
                ans = s;
                x = a;
                y = b;
                z = c;
            }
        }
    }
    cout << cnt << "\n"
         << x << " " << y << " " << z;
}
