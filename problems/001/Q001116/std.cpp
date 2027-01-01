#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    double s = 0;
    for (int i = 1; i <= n; ++i)
    {
        double x;
        cin >> x;
        s = hypot(s, x);
    }
    printf("%.12e\n", s / sqrt((double)n));
}
