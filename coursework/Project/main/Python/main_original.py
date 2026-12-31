from mpi4py import MPI

def main():
    print(f"Hello, World! I am process {MPI.COMM_WORLD.Get_rank()} of {MPI.COMM_WORLD.Get_size()} on Python.")
    return 

