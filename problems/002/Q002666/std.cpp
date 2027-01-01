#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int a[N], b[N], s[N];
int main()
{
    int n, top = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &b[i]);
    for (int i = 1; i <= n; ++i)
    {
        while (top)
        {
            int j = s[top];
            bool x = a[i] > a[j], y = b[i] > b[j];
            if (x != y)
            {
                cout << i - 1;
                return 0;
            }
            if (!x)
                break;
            top--;
        }
        s[++top] = i;
    }
    cout << n;
}
