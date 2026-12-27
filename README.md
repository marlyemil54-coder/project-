matrix matrix::div(matrix mat2) {
      if (mat2.rows != mat2.cols || cols != mat2.rows)
        return matrix();

    matrix inv = mat2.inverse();
    if (inv.rows == 0) 
        return matrix();

    return multip(inv);
}
