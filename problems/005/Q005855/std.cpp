#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, k, t = 0;
    cin >> a >> b >> k;
    while (a && b)
    {
        if (a / b >= k)
        {
            t += a / (b * k);
            a %= b * k;
        }
        else if (b / a >= k)
        {
            t += b / (a * k);
            b %= a * k;
        }
        else
            break;
    }
    cout << a << " " << b << " " << t;
}
