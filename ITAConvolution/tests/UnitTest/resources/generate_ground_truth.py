from pathlib import Path
from matplotlib import pyplot as plt

import numpy as np

# get the current script dir
script_dir = Path(__file__).parent


def generate_up_filter_results():
    block_lengths = [32, 64, 128, 256, 512]
    filter_lengths = [8, 16, 32, 64, 128, 1024]

    for block_length in block_lengths:
        for filter_length in filter_lengths:
            input_signal = 2 * (
                np.random.random_sample((block_length,)).astype(np.float32) + 0.5
            )
            bins = np.linspace(0, 2 * np.pi, int(np.floor(filter_length / 2 + 1)))
            transfer_function = (0.5 * np.sin(bins).astype(np.complex64) + 1) * np.exp(
                -1j * (bins + np.pi)
            )
            impulse_response = np.fft.irfft(transfer_function, filter_length)
            # impulse_response = np.zeros(filter_length)
            # impulse_response[0] = 1

            output_signal = np.convolve(input_signal, impulse_response, mode="full")
            output_signal = output_signal[:block_length]

            base_name = f"UpFilter_{block_length}_{filter_length}"
            np.savetxt(script_dir / f"{base_name}.txt", [output_signal], delimiter="\n")

            base_name = f"UpFilter_{block_length}_{filter_length}_input"
            np.savetxt(script_dir / f"{base_name}.txt", [input_signal], delimiter="\n")

            base_name = f"UpFilter_{block_length}_{filter_length}_impulse_response"
            np.savetxt(
                script_dir / f"{base_name}.txt", [impulse_response], delimiter="\n"
            )


if __name__ == "__main__":
    generate_up_filter_results()
