#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int a[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    deque<int> q;
    for (int i = n; i >= 1; --i)
    {
        if (!q.empty())
        {
            for (int j = 0; j < a[i] % 3; ++j)
            {
                int x = q.back();
                q.pop_back();
                q.push_front(x);
            }
        }
        q.push_front(a[i]);
    }
    for (int x : q)
        printf("%d ", x);
}
