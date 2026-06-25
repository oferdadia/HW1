import sys
import math

def euclidean_distance(p, q):
    """
    Calculate the Euclidean distance between two vectors.
    Formula: sqrt((p1-q1)^2 + (p2-q2)^2 + ... + (pd-qd)^2)
    """
    return math.sqrt(sum((p[i] - q[i]) ** 2 for i in range(len(p))))

def main():
    try:
        args = sys.argv
        
        # Validate number of command-line arguments
        if len(args) < 2 or len(args) > 3:
            print("An Error Has Occured")
            sys.exit(1)

        # Validate K (Number of clusters)
        try:
            # We attempt to parse as float first to catch unnatural numbers inputs
            k_float = float(args[1])
            K = int(k_float)
            if K != k_float: 
                print("Incorrect number of clusters!")
                sys.exit(1)
        except ValueError:
            print("Incorrect number of clusters!")
            sys.exit(1)

        # Validate iter (Maximum iterations)
        if len(args) == 3:
            try:
                iter_float = float(args[2])
                iter_num = int(iter_float)
                if iter_num != iter_float:
                    print("Incorrect maximum iteration!")
                    sys.exit(1)
            except ValueError:
                print("Incorrect maximum iteration!")
                sys.exit(1)
        else:
            # If iter is not provided, default value is 400
            iter_num = 400

        # Validate max iterations boundary
        if not (1 < iter_num < 800):
            print("Incorrect maximum iteration!")
            sys.exit(1)

        # Read Data from STDIN
        datapoints = []
        for line in sys.stdin:
            #clear whitespace characters
            line = line.strip()
            # Ignore empty rows as mentioned in the expected behavior
            if not line:
                continue  
            
            # Split the line by comma and convert elements to float
            datapoints.append([float(x) for x in line.split(',')])

        N = len(datapoints)
        
        # Validate K against N after dataset length is known
        if not (1 < K < N):
            print("Incorrect number of clusters!")
            sys.exit(1)

        if N <= 2:
            print("An Error Has Occurred")
            sys.exit(1)

        # Dimension of the vectors
        d = len(datapoints[0])
        
        # Initialize centroids as the first K datapoints
        centroids = [datapoints[i][:] for i in range(K)]

        # Convergence threshold
        epsilon = 0.001
        
        # Main K-means loop
        for _ in range(iter_num):
            
            # Initialize empty clusters for the current iteration
            clusters = [[] for _ in range(K)]
            
            # Assign every datapoint to the closest cluster
            for x in datapoints:
                min_dist = float('inf')
                closest_k = -1
                for k in range(K):
                    dist = euclidean_distance(x, centroids[k])
                    if dist < min_dist:
                        min_dist = dist
                        closest_k = k
                clusters[closest_k].append(x)
            
            # Update the centroids
            converged = True
            for k in range(K):
                # Avoid division by zero if a cluster somehow becomes empty
                if not clusters[k]:
                    continue 
                    
                # Calculate the sum of all points in the cluster
                new_centroid = [0.0] * d
                for point in clusters[k]:
                    for j in range(d):
                        new_centroid[j] += point[j]
                        
                # Divide by the cluster size to get the mean
                cluster_size = len(clusters[k])
                new_centroid = [val / cluster_size for val in new_centroid]
                
                # Check convergence condition (delta_mu < epsilon)
                delta_mu = euclidean_distance(centroids[k], new_centroid)
                if delta_mu >= epsilon:
                    converged = False
                    
                # Assign the newly calculated centroid back
                centroids[k] = new_centroid
                
            # Stop iterating if all centroids converged
            if converged:
                break

        # Output the calculated centroids to STDOUT
        for centroid in centroids:
            # Format to 4 decimal places 
            print(",".join(["%.4f" % c for c in centroid]))

    except Exception:
        # Catch any general unhandled errors (e.g., malformed input file)
        print("An Error Has Occurred")
        sys.exit(1)
        
    # Successful execution
    sys.exit(0)

if __name__ == "__main__":
    main()