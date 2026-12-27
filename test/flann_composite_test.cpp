#include <gtest/gtest.h>
#include <flann/flann.hpp>

using namespace flann;

TEST(CompositeIndexTest, NeighboursAreDistinct)
{
    float data[] = {0, 1, 2, 3};
    Matrix<float> dataset(data, 4, 1);
    Matrix<float> query(data, 1, 1);
    CompositeIndex<L2<float> > index(dataset, CompositeIndexParams(1));
    index.buildIndex();

    SearchParams params(FLANN_CHECKS_UNLIMITED);
    for (int heap = 0; heap < 2; ++heap) {
        params.use_heap = heap ? FLANN_True : FLANN_False;
        std::vector<std::vector<size_t> > indices;
        std::vector<std::vector<float> > dists;
        ASSERT_EQ(3, index.knnSearch(query, indices, dists, 3, params));
        EXPECT_EQ(0u, indices[0][0]);
        EXPECT_EQ(1u, indices[0][1]);
        EXPECT_EQ(2u, indices[0][2]);
    }
}

TEST(CompositeIndexTest, CountCoincidentPointsOnceEach)
{
    float data[66] = {};
    Matrix<float> dataset(data, 66, 1);
    Matrix<float> query(data, 1, 1);
    CompositeIndex<L2<float> > index(dataset, CompositeIndexParams(1, 128));
    index.buildIndex();
    for (size_t i = 0; i < 64; ++i) index.removePoint(i);

    std::vector<std::vector<size_t> > indices;
    std::vector<std::vector<float> > dists;
    SearchParams params;
    ASSERT_EQ(2, index.radiusSearch(query, indices, dists, 1, params));
    EXPECT_NE(indices[0][0], indices[0][1]);
    params.max_neighbors = 0;
    EXPECT_EQ(2, index.radiusSearch(query, indices, dists, 1, params));
}

int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
