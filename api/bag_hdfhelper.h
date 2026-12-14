#ifndef BAG_HDFHELPER_H
#define BAG_HDFHELPER_H

#include "bag_georefmetadatalayer.h"
#include "bag_config.h"
#include "bag_types.h"
#include "bag_valuetable.h"

#include <string>


//! Forward declarations of HDF5 classes used, to avoid exposing dependencies
//! to users of this library.
namespace H5 {

class AtomType;
class Attribute;
class CompType;
class DataSet;
class H5File;
class PredType;

}  // namespace H5


namespace BAG {

BAG_API ::H5::CompType createH5compType(LayerType layerType,
    GroupType groupType);

BAG_API ::H5::CompType createH5fileCompType(const RecordDefinition& definition);

BAG_API ::H5::CompType createH5memoryCompType(const RecordDefinition& definition);

BAG_API uint64_t getChunkSize(const ::H5::H5File& h5file,
    const std::string& path);

BAG_API int getCompressionLevel(const ::H5::H5File& h5file,
    const std::string& path);

BAG_API size_t getRecordSize(const RecordDefinition& definition);

BAG_API const ::H5::AtomType& getH5fileType(DataType type);

BAG_API const ::H5::AtomType& getH5memoryType(DataType type);

// Native in-memory HDF5 type matching a fixed-size C++ scalar. Reading a scalar
// attribute with this (rather than the attribute's own file datatype) makes
// HDF5 convert to the destination type and write exactly sizeof(T) bytes.
template <typename T>
const ::H5::PredType& getNativeMemType();

template <> const ::H5::PredType& getNativeMemType<float>();
template <> const ::H5::PredType& getNativeMemType<double>();
template <> const ::H5::PredType& getNativeMemType<uint8_t>();
template <> const ::H5::PredType& getNativeMemType<uint32_t>();

BAG_API ::H5::Attribute createAttribute(const ::H5::DataSet& h5dataSet,
    const ::H5::PredType& attributeType, const char* path);

BAG_API void createAttributes(const ::H5::DataSet& h5dataSet,
    const ::H5::PredType& attributeType, const std::vector<const char*>& paths);

template <typename T>
void writeAttributes(const ::H5::DataSet& h5dataSet,
    const ::H5::PredType& attributeType, T value,
    const std::vector<const char*>& paths);

template <typename T>
void writeAttribute(const ::H5::DataSet& h5dataSet,
    const ::H5::PredType& attributeType, T value, const char* path);

}  // namespace BAG

#endif  // BAG_HDFHELPER_H

