#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, c, ans = 0;
    cin >> a >> b;
    long long g = gcd(a, b);
    a /= g;
    b /= g;
    for (int p : {2, 3, 5})
    {
        cin >> c;
        while (a % p == 0)
        {
            a /= p;
            ans += c;
        }
        while (b % p == 0)
        {
            b /= p;
            ans += c;
        }
    }
    cout << (a == 1 && b == 1 ? ans : -1);
}
