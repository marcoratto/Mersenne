import java.math.BigDecimal;

public class Mersenne {

    private static final BigDecimal TWO = new BigDecimal(2);

public static void main(String[] args) {
        BigDecimal num = TWO.pow(136279841).subtract(BigDecimal.ONE);
        System.out.println(num.toString());
    }
}

