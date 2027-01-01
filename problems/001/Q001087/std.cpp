#include <bits/stdc++.h>
using namespace std;
int main()
{
    int a, u, b, v, t;
    cin >> a >> u >> b >> v >> t;
    double timeused = (double)a / u + (double)b / v + t;
    printf("%.10f\n", (a + b) / timeused);
}
