#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <random>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <fstream> 

class Point {
    private:
        double x, y;
        int cluster_id;
    public:
        Point(double x, double y) : x(x), y(y), cluster_id(-1) {};

        double getX() const { return x; }
        double getY() const { return y; }
        int getCluster_id() const { return cluster_id; }

        void setCluster_id(int id) { cluster_id = id; }

        double distance(const Point &other) const {
            return std::sqrt((x - other.x) * (x - other.x) + 
                            (y - other.y) * (y - other.y));
    }
};

class Cluster {
    private:
        int cluster_id;
        Point centroid;
        Point old_centroid;
        std::vector<Point*> points;
    public:
        Cluster(int id, Point centroid) : cluster_id(id), centroid(centroid), old_centroid(centroid) {}

        int getId() const { return cluster_id; }
        Point getCentroid() const { return centroid; }
        Point getOld_centroid() const { return old_centroid; }
        int getQuantity() { return points.size(); }
        const std::vector<Point*>& getPoints() const { return points; }

        void addPoint(Point *point) {
            if (point != nullptr) {
                points.push_back(point);
                point->setCluster_id(this->cluster_id);
            }
        }

        void clearPoints() {
            points.clear();
        }

        void updateCentroid() {
            old_centroid = centroid;
            if (points.empty()) { return; }
            double sum_x = 0, sum_y = 0;
            for (Point *point : points) {
                sum_x += point->getX();
                sum_y += point->getY();
            }
            centroid = Point(sum_x / points.size(), sum_y / points.size());
        }
};

class KMeans {
    private:
        std::vector<Point> dataset = {
            Point(23, 81), Point(67, 12), Point(45, 93), Point(88, 27), Point(12, 65),
            Point(91, 44), Point(33, 76), Point(59, 8), Point(77, 51), Point(5, 89),
            Point(42, 15), Point(95, 71), Point(28, 34), Point(63, 82), Point(19, 47),
            Point(84, 23), Point(51, 66), Point(37, 9), Point(72, 58), Point(8, 72),
            Point(46, 31), Point(89, 85), Point(25, 19), Point(68, 43), Point(14, 94),
            Point(79, 26), Point(55, 77), Point(31, 52), Point(83, 13), Point(21, 68),
            Point(49, 37), Point(92, 62), Point(35, 84), Point(71, 29), Point(17, 41),
            Point(87, 55), Point(53, 21), Point(39, 73), Point(75, 46), Point(9, 78),
            Point(43, 32), Point(96, 67), Point(27, 24), Point(64, 53), Point(16, 87),
            Point(81, 35), Point(57, 79), Point(29, 14), Point(85, 48), Point(11, 63),
            Point(47, 28), Point(93, 74), Point(32, 39), Point(69, 57), Point(18, 92),
            Point(86, 22), Point(54, 69), Point(36, 17), Point(78, 42), Point(7, 83),
            Point(44, 36), Point(97, 59), Point(26, 25), Point(65, 49), Point(13, 71),
            Point(82, 33), Point(58, 86), Point(34, 11), Point(76, 54), Point(3, 96),
            Point(48, 38), Point(94, 64), Point(30, 45), Point(66, 78), Point(15, 29),
            Point(89, 16), Point(52, 72), Point(38, 27), Point(74, 61), Point(6, 88),
            Point(41, 34), Point(98, 53), Point(24, 18), Point(62, 47), Point(20, 75),
            Point(88, 31), Point(56, 68), Point(33, 23), Point(73, 56), Point(10, 82),
            Point(45, 42), Point(99, 79), Point(22, 35), Point(61, 44), Point(19, 67)
            };
        std::vector<Cluster> clusters;
        int k;
        int current_iteration = 0;
    
        void savePlotData() {
            std::string filename = "iteration_" + std::to_string(current_iteration) + ".dat";
            std::string full_path = "C:/Users/ArtAcerNitro5/VisualStudioCode/OS/Laba_OS_2/" + filename;

            std::ofstream file(full_path);

            if (!file) {
                return;
            }
        
            // Сохраняем центроиды отдельным блоком
            file << "# Centroids for iteration " << current_iteration << "\n";
            for (int i = 0; i < clusters.size(); i++) {
                file << clusters[i].getCentroid().getX() << " " 
                     << clusters[i].getCentroid().getY() << " " 
                     << i << "\n";
            }
            file << "\n\n";
        
            // Сохраняем точки кластеров
            for (int i = 0; i < clusters.size(); i++) {
                file << "# Cluster " << i << " points\n";

                for (const Point* point : clusters[i].getPoints()) {
                    file << point->getX() << " " << point->getY() << " " << i << "\n";
                }
                file << "\n\n";
            }

            file.close();
        }

    public:
        KMeans(int k, unsigned int seed = 23) : k(k) {
            std::srand(seed);
            initCentroids(k);
        }

        void initCentroids(int k) {
            for (int i = 0; i < k; i++) {
                int rand_idx = rand() % dataset.size();
                Point centroid = dataset[rand_idx];
                clusters.push_back(Cluster(i, centroid));
            }
        }

        std::vector<Cluster> getClusters() { return clusters; }

        void ToClusters() {
            for (Cluster &cluster : clusters) {
                cluster.clearPoints();
            }
            for (Point &point : dataset) {
                double min_distance = std::numeric_limits<double>::max();
                int idx = -1;
                for(Cluster &cluster : clusters) {
                    double distance = point.distance(cluster.getCentroid());
                    if (distance < min_distance) {
                        min_distance = distance;
                        idx = cluster.getId();
                    }
                }
                point.setCluster_id(idx);
                clusters[idx].addPoint(&point);
            }
        }
    
        bool hasConverged(double epsilon = 0.1) {
            for (Cluster& cluster : clusters) {
                Point old_centroid = cluster.getOld_centroid();
                Point new_centroid = cluster.getCentroid();
                double movement = old_centroid.distance(new_centroid);
                if (movement > epsilon) {
                    return false;
                }
            }
            return true;
        }
    
        void run(int max_iterations = 30) {
            for (int iter = 0; iter < max_iterations; iter++) {
                current_iteration = iter + 1;
                ToClusters();

                savePlotData();

                for (Cluster& cluster : clusters) {
                    cluster.updateCentroid();
                }

                std::cout << "Итерация " << current_iteration << std::endl;
                if (hasConverged()) {
                    std::cout << "Алгоритм сошелся на итерации " << current_iteration << std::endl;
                    break;
                }
            }
}

    void printResults() {
        for (int i = 0; i < clusters.size(); i++) {
            std::cout << "Кластер " << i << " (центроид: " 
                      << clusters[i].getCentroid().getX() << ", " 
                      << clusters[i].getCentroid().getY() << "): " 
                      << clusters[i].getQuantity() << " точек" << std::endl;
        }
    }
};

int main() {
    KMeans kmeans(4);
    kmeans.run();
    kmeans.printResults();
    return 0;
}