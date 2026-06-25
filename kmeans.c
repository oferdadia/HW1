#include <stdio.h>
#include <stdlib.h>

#define EPSILON_SQUARED 0.000001

/* Helper structure to store the dataset dynamically */
typedef struct {
    double **data;
    int n;
    int d;
} Dataset;

int validate_args(int argc, char *argv[], int *k, int *max_iter);
Dataset read_input(void);
void free_dataset(Dataset *dataset);
double squared_euclidean_distance(double *p, double *q, int d);
int run_kmeans(Dataset *dataset, int k, int max_iter, double **centroids);

int main(int argc, char *argv[]) {
    int k = 0;
    int max_iter = 400;
    int i = 0;
    int j = 0;
    int args_valid = 0;
    Dataset dataset = {NULL, 0, 0};
    double **centroids = NULL;

    args_valid = validate_args(argc, argv, &k, &max_iter);
    if (args_valid != 0) {
        if (args_valid == 1) {
            printf("Incorrect number of clusters!\n");
        } else {
            printf("Incorrect maximum iteration!\n");
        }
        return 1;
    }

    dataset = read_input();
    if (dataset.data == NULL || dataset.n == 0) {
        printf("An Error Has Occurred\n");
        return 1;
    }

    if (k >= dataset.n) {
        printf("Incorrect number of clusters!\n");
        free_dataset(&dataset);
        return 1;
    }

    centroids = (double **)malloc(k * sizeof(double *));
    if (centroids == NULL) {
        printf("An Error Has Occurred\n");
        free_dataset(&dataset);
        return 1;
    }

    for (i = 0; i < k; i++) {
        centroids[i] = (double *)malloc(dataset.d * sizeof(double));
        if (centroids[i] == NULL) {
            printf("An Error Has Occurred\n");
            for (j = 0; j < i; j++) {
                free(centroids[j]);
            }
            free(centroids);
            free_dataset(&dataset);
            return 1;
        }
    }

    for (i = 0; i < k; i++) {
        for (j = 0; j < dataset.d; j++) {
            centroids[i][j] = dataset.data[i][j];
        }
    }

    if (run_kmeans(&dataset, k, max_iter, centroids) != 0) {
        printf("An Error Has Occurred\n");
        for (i = 0; i < k; i++) {
            free(centroids[i]);
        }
        free(centroids);
        free_dataset(&dataset);
        return 1;
    }

    for (i = 0; i < k; i++) {
        for (j = 0; j < dataset.d; j++) {
            printf("%.4f", centroids[i][j]);
            if (j < dataset.d - 1) {
                printf(",");
            }
        }
        printf("\n");
    }

    for (i = 0; i < k; i++) {
        free(centroids[i]);
    }
    free(centroids);
    free_dataset(&dataset);

    return 0;
}

int validate_args(int argc, char *argv[], int *k, int *max_iter) {
    char *endptr;
    long val_k;
    long val_iter;

    if (argc < 2 || argc > 3) {
        return 1;
    }

    val_k = strtol(argv[1], &endptr, 10);
    if (*endptr != '\0' || val_k <= 1) {
        return 1;
    }
    *k = (int)val_k;

    if (argc == 3) {
        val_iter = strtol(argv[2], &endptr, 10);
        if (*endptr != '\0' || val_iter <= 1 || val_iter >= 800) {
            return 2;
        }
        *max_iter = (int)val_iter;
    }

    return 0;
}

Dataset read_input(void) {
    Dataset dataset = {NULL, 0, 0};
    int capacity = 200;
    double *current_point = NULL;
    int d_capacity = 10;
    int d_count = 0;
    double val;
    int ch;
    int i;
    double **tmp_data;
    double *tmp_point;

    dataset.data = (double **)malloc(capacity * sizeof(double *));
    if (dataset.data == NULL) {
        return dataset;
    }

    current_point = (double *)malloc(d_capacity * sizeof(double));
    if (current_point == NULL) {
        free(dataset.data);
        dataset.data = NULL;
        return dataset;
    }

    while (scanf("%lf", &val) == 1) {
        if (d_count >= d_capacity) {
            d_capacity *= 2;
            tmp_point = (double *)realloc(current_point, d_capacity * sizeof(double));
            if (tmp_point == NULL) {
                free(current_point);
                free_dataset(&dataset);
                dataset.data = NULL;
                dataset.n = 0;
                return dataset;
            }
            current_point = tmp_point;
        }

        current_point[d_count] = val;
        d_count++;

        ch = getchar();
        if (ch == '\n' || ch == '\r' || ch == EOF) {
            if (dataset.d == 0) {
                dataset.d = d_count;
            } else if (d_count != dataset.d) {
                free(current_point);
                free_dataset(&dataset);
                dataset.data = NULL;
                dataset.n = 0;
                return dataset;
            }

            if (dataset.n >= capacity) {
                capacity *= 2;
                tmp_data = (double **)realloc(dataset.data, capacity * sizeof(double *));
                if (tmp_data == NULL) {
                    free(current_point);
                    free_dataset(&dataset);
                    dataset.data = NULL;
                    dataset.n = 0;
                    return dataset;
                }
                dataset.data = tmp_data;
            }

            dataset.data[dataset.n] = (double *)malloc(dataset.d * sizeof(double));
            if (dataset.data[dataset.n] == NULL) {
                free(current_point);
                free_dataset(&dataset);
                dataset.data = NULL;
                dataset.n = 0;
                return dataset;
            }
            for (i = 0; i < dataset.d; i++) {
                dataset.data[dataset.n][i] = current_point[i];
            }
            dataset.n++;
            d_count = 0;

            if (ch == EOF) {
                break;
            }
        } else if (ch != ',') {
            free(current_point);
            free_dataset(&dataset);
            dataset.data = NULL;
            dataset.n = 0;
            return dataset;
        }
    }

    free(current_point);
    return dataset;
}

void free_dataset(Dataset *dataset) {
    int i;
    if (dataset->data != NULL) {
        for (i = 0; i < dataset->n; i++) {
            free(dataset->data[i]);
        }
        free(dataset->data);
        dataset->data = NULL;
    }
}

double squared_euclidean_distance(double *p, double *q, int d) {
    double sum = 0.0;
    int i;
    for (i = 0; i < d; i++) {
        sum += (p[i] - q[i]) * (p[i] - q[i]);
    }
    return sum;
}

int run_kmeans(Dataset *dataset, int k, int max_iter, double **centroids) {
    int iter_count = 0;
    int converged = 0;
    int i;
    int j;
    int m;
    int *cluster_assignments = NULL;
    int *cluster_sizes = NULL;
    double **new_centroids = NULL;

    cluster_assignments = (int *)malloc(dataset->n * sizeof(int));
    cluster_sizes = (int *)malloc(k * sizeof(int));
    new_centroids = (double **)malloc(k * sizeof(double *));

    if (cluster_assignments == NULL || cluster_sizes == NULL || new_centroids == NULL) {
        free(cluster_assignments);
        free(cluster_sizes);
        free(new_centroids);
        return 1;
    }

    for (i = 0; i < k; i++) {
        new_centroids[i] = (double *)calloc(dataset->d, sizeof(double));
        if (new_centroids[i] == NULL) {
            for (j = 0; j < i; j++) {
                free(new_centroids[j]);
            }
            free(new_centroids);
            free(cluster_sizes);
            free(cluster_assignments);
            return 1;
        }
    }

    while (iter_count < max_iter && !converged) {
        for (i = 0; i < k; i++) {
            cluster_sizes[i] = 0;
            for (j = 0; j < dataset->d; j++) {
                new_centroids[i][j] = 0.0;
            }
        }

        for (i = 0; i < dataset->n; i++) {
            int min_idx = 0;
            double min_dist = squared_euclidean_distance(dataset->data[i], centroids[0], dataset->d);

            for (m = 1; m < k; m++) {
                double dist = squared_euclidean_distance(dataset->data[i], centroids[m], dataset->d);
                if (dist < min_dist) {
                    min_dist = dist;
                    min_idx = m;
                }
            }

            cluster_assignments[i] = min_idx;
            cluster_sizes[min_idx]++;
            for (j = 0; j < dataset->d; j++) {
                new_centroids[min_idx][j] += dataset->data[i][j];
            }
        }

        for (i = 0; i < k; i++) {
            if (cluster_sizes[i] > 0) {
                for (j = 0; j < dataset->d; j++) {
                    new_centroids[i][j] /= cluster_sizes[i];
                }
            } else {
                for (j = 0; j < dataset->d; j++) {
                    new_centroids[i][j] = centroids[i][j];
                }
            }
        }

        converged = 1;
        for (i = 0; i < k; i++) {
            if (squared_euclidean_distance(centroids[i], new_centroids[i], dataset->d) >= EPSILON_SQUARED) {
                converged = 0;
                break;
            }
        }

        for (i = 0; i < k; i++) {
            for (j = 0; j < dataset->d; j++) {
                centroids[i][j] = new_centroids[i][j];
            }
        }

        iter_count++;
    }

    for (i = 0; i < k; i++) {
        free(new_centroids[i]);
    }
    free(new_centroids);
    free(cluster_sizes);
    free(cluster_assignments);

    return 0;
}
