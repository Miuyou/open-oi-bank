#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    priority_queue<int, vector<int>, greater<int>> a;
    priority_queue<int> b;
    long long sum = 0;
    while (q--)
    {
        int op, x;
        scanf("%d", &op);
        if (op == 1)
        {
            scanf("%d", &x);
            b.push(x);
            if (!a.empty() && a.top() < b.top())
            {
                int u = a.top(), v = b.top();
                a.pop();
                b.pop();
                a.push(v);
                b.push(u);
                sum += v - u;
            }
        }
        else if (op == 2)
        {
            if (!b.empty())
            {
                sum += b.top();
                a.push(b.top());
                b.pop();
            }
        }
        else if (!a.empty())
        {
            sum -= a.top();
            b.push(a.top());
            a.pop();
        }
        printf("%d %lld\n", (int)a.size(), sum);
    }
}
