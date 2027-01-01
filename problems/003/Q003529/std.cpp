#include <bits/stdc++.h>
using namespace std;
int main()
{
    int a, b;
    char x = 'A', y = 'B';
    cin >> a >> b;
    if (a < b)
        swap(a, b), swap(x, y);
    int q = a / (b + 1), r = a % (b + 1);
    cout << q + (r > 0) << "\n";
    for (int i = 0; i <= b; ++i)
    {
        for (int j = 0; j < q + (i < r); ++j)
            putchar(x);
        if (i < b)
            putchar(y);
    }
}
