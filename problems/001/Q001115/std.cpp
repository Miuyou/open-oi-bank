#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, n;
    cin >> a >> b >> n;
    if (!n || !b)
        cout << 0;
    else if (b == 1000000000000LL)
        cout << a;
    else
    {
        double p = b / 1e12;
        printf("%.12f\n", -a * expm1(n * log1p(-p)));
    }
}
