
long largestRectangle(int h_count, int* h)
{
    int stack[h_count];
    int top = -1;
    int i;
    long maxArea = 0;

    for (i = 0; i <= h_count; i++)
    {
        while (top != -1 &&
               (i == h_count || h[stack[top]] >= h[i]))
        {
            int height = h[stack[top]];
            top--;

            int width;

            if (top == -1)
            {
                width = i;
            }
            else
            {
                width = i - stack[top] - 1;
            }

            long area = (long)height * width;

            if (area > maxArea)
            {
                maxArea = area;
            }
        }

        if (i < h_count)
        {
            stack[++top] = i;
        }
    }

    return maxArea;
}
