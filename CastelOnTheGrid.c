int minimumMoves(int grid_count, char** grid,
                 int startX, int startY,
                 int goalX, int goalY) {

    int n = grid_count;

    int visited[n][n];

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            visited[i][j] = -1;
        }
    }

    int queueX[n * n], queueY[n * n];

    int front = 0, rear = 0;

    queueX[rear] = startX;
    queueY[rear] = startY;
    rear++;

    visited[startX][startY] = 0;

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    while(front < rear) {

        int x = queueX[front];
        int y = queueY[front];
        front++;

        if(x == goalX && y == goalY)
            return visited[x][y];

        for(int d = 0; d < 4; d++) {

            int nx = x + dx[d];
            int ny = y + dy[d];

            while(nx >= 0 && nx < n &&
                  ny >= 0 && ny < n &&
                  grid[nx][ny] == '.') {

                if(visited[nx][ny] == -1) {

                    visited[nx][ny] = visited[x][y] + 1;

                    queueX[rear] = nx;
                    queueY[rear] = ny;
                    rear++;
                }

                nx += dx[d];
                ny += dy[d];
            }
        }
    }

    return -1;
}