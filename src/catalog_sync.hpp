#pragma once
#include "catalog.hpp"
#include "romm_api.hpp"
namespace romm {
std::string catalog_identity(const RomMApi& api);
Catalog::Json synchronize_catalog(Catalog& catalog, const RomMApi& api,
                                  std::uint64_t page_size = 100);
} // namespace romm
