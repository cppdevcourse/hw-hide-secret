#include <cstddef>
#include <cstring>
#include <vector>

const char kSecretReplacer = 'x';

void hide_secret(char* const text, const char* const secret) {
    if (text == nullptr || secret == nullptr) {
        return;
    }

    auto text_len = std::strlen(text);
    auto secret_len = std::strlen(secret);

    if (text_len == 0 || secret_len == 0 || text_len < secret_len) {
        return;
    }

    std::vector<size_t> secret_start_indices{};
    for (size_t i = 0; i < text_len - secret_len + 1; ++i) {
        auto found_match = true;

        for (size_t j = 0; j < secret_len; ++j) {
            if (text[i+j] != secret[j]) {
                found_match = false;
                break;
            }
        }
        if (!found_match) {
            continue;
        }

        secret_start_indices.push_back(i);
    }

    for (const auto idx : secret_start_indices) {
        for (size_t i = idx; i < idx + secret_len; ++i) {
            text[i] = kSecretReplacer;
        }
    }
}
