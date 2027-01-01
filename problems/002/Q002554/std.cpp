#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int a[N], p[N];
int main()
{
    int n, top = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        while (top && a[p[top]] < a[i])
            top--;
        printf("%d ", i - p[top] - 1);
        p[++top] = i;
    }
}
