#include "lib/flight.hpp"
#include "lib/base.hpp"

#include <fstream>

namespace flight {

constexpr u32 VERSION = 1;
constexpr u8 MAGIC[4] = {'F', 'L', 'I', 'G'};

Flight load_stream(std::istream &i, bool &success) {
  Flight flight;

  constexpr u64 header_size = 4 + 4 + 8 + 8;
  u8 header[header_size];
  if (!i.read(reinterpret_cast<char *>(header), sizeof(header))) {
    success = false;
    return Flight{};
  }

  u64 sample_count;
  f64 sample_rate;
  {
    u8 *p = header;
    u8 magic[4];
    bin_read_bytes(magic, 4, p + 0);
    u32 version = bin_read_u32(p + 4);
    sample_count = bin_read_u64(p + 8);
    sample_rate = bin_read_f64(p + 16);

    if (std::memcmp(magic, MAGIC, 4) != 0 || version != VERSION) {
      success = false;
      return Flight{};
    }
  }
  flight.sample_rate = sample_rate;
  flight.sample.resize(sample_count);

  constexpr u64 sample_size = 2*3*8 + 2*4*8;
  std::vector<u8> body(sample_size * flight.sample.size());
  if (!i.read(reinterpret_cast<char *>(body.data()), body.size())) {
    success = false;
    return Flight{};
  }

  for (u64 j = 0; j < sample_count; ++j) {
    u8 *p = body.data() + j*sample_size;
    flight.sample[j].p.x = bin_read_f64(p + 0);
    flight.sample[j].p.y = bin_read_f64(p + 8);
    flight.sample[j].p.z = bin_read_f64(p + 16);
    flight.sample[j].v.x = bin_read_f64(p + 24);
    flight.sample[j].v.y = bin_read_f64(p + 32);
    flight.sample[j].v.z = bin_read_f64(p + 40);
    flight.sample[j].q.x = bin_read_f64(p + 48);
    flight.sample[j].q.y = bin_read_f64(p + 56);
    flight.sample[j].q.z = bin_read_f64(p + 64);
    flight.sample[j].q.w = bin_read_f64(p + 72);
    flight.sample[j].w.x = bin_read_f64(p + 80);
    flight.sample[j].w.y = bin_read_f64(p + 88);
    flight.sample[j].w.z = bin_read_f64(p + 96);
    flight.sample[j].w.w = bin_read_f64(p + 104);
  }

  success = true;
  return flight;
}

Flight load(const std::string &path, bool &success) {
  std::ifstream i(path, std::ios::binary);
  return load_stream(i, success);
}

bool store_stream(std::ostream &o, const Flight &flight) {
  constexpr u64 header_size = 4 + 4 + 8 + 8;
  constexpr u64 sample_size = 2*3*8 + 2*4*8;
  std::vector<u8> file(header_size + sample_size * flight.sample.size());

  u8 *p = file.data();
  bin_write_bytes(MAGIC, 4, p + 0);
  bin_write_u32(VERSION, p + 4);
  bin_write_u64(flight.sample.size(), p + 8);
  bin_write_f64(flight.sample_rate, p + 16);

  for (u64 i = 0; i < flight.sample.size(); ++i) {
    u8 *p = file.data() + header_size + i*sample_size;
    bin_write_f64(flight.sample[i].p.x, p + 0);
    bin_write_f64(flight.sample[i].p.y, p + 8);
    bin_write_f64(flight.sample[i].p.z, p + 16);
    bin_write_f64(flight.sample[i].v.x, p + 24);
    bin_write_f64(flight.sample[i].v.y, p + 32);
    bin_write_f64(flight.sample[i].v.z, p + 40);
    bin_write_f64(flight.sample[i].q.x, p + 48);
    bin_write_f64(flight.sample[i].q.y, p + 56);
    bin_write_f64(flight.sample[i].q.z, p + 64);
    bin_write_f64(flight.sample[i].q.w, p + 72);
    bin_write_f64(flight.sample[i].w.x, p + 80);
    bin_write_f64(flight.sample[i].w.y, p + 88);
    bin_write_f64(flight.sample[i].w.z, p + 96);
    bin_write_f64(flight.sample[i].w.w, p + 104);
  }

  if (!o.write(reinterpret_cast<const char *>(file.data()), file.size())) {
    return false;
  }
  return true;
}

bool store(const std::string &path, const Flight &flight) {
  std::ofstream o(path, std::ios::binary);
  if (!store_stream(o, flight)) return false;
  o.close();
  return !o.fail();
}

}  // namespace flight
