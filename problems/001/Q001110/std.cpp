#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    long double sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        long double a;
        cin >> a;
        sum += log(a);
    }
    printf("%.12Lf\n", exp(sum / n));
}
